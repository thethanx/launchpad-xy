#!/usr/bin/env python3
"""Personal Open-XY firmware environment.

`recipe.json` says exactly what goes into the firmware. Feature worktrees hold
unfinished work. `build` makes an immutable delivery from the recipe's pins and
writes a receipt beside it. No command touches the device.

    python3 tools/opxy.py recipe show
    python3 tools/opxy.py recipe validate
    python3 tools/opxy.py recipe pin --sdk origin/staging
    python3 tools/opxy.py feature new shift-bend
    python3 tools/opxy.py contrib check shift-bend
    python3 tools/opxy.py build --plan
    python3 tools/opxy.py build
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
WORKSPACE = ROOT.parent
RECIPE = ROOT / 'recipe.json'
HISTORY = ROOT / 'history'
BUILDS = ROOT / 'builds'
SOURCES = ROOT / 'sources'
WORKTREES = ROOT / 'worktrees'
SCRATCH = ROOT / 'scratch'
OPEN_XY = WORKSPACE / 'open-xy'
SHA = re.compile(r'^[0-9a-f]{40}$')
PERSONAL = ('recipe.json', 'tools', 'workflow.md', 'AGENTS.md', 'README.md', 'history')


class Fail(Exception):
    """A request the environment refuses; the message says why."""


def say(text):
    print(text)


def fail(text):
    raise Fail(text)


def now():
    return datetime.now(timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')


def stamp():
    return datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%S')


def expand(value):
    """A path in the recipe: `~` expanded, relative paths from the workspace root."""
    path = Path(os.path.expanduser(value))
    return path if path.is_absolute() else (WORKSPACE / path)


def relative(path):
    path = Path(path)
    try:
        return path.relative_to(ROOT).as_posix()
    except ValueError:
        return str(path)


# --- git -------------------------------------------------------------------


def git(*args, cwd=None, check=True):
    result = subprocess.run(['git', *args], cwd=str(cwd or WORKSPACE), capture_output=True, text=True)
    if check and result.returncode != 0:
        fail(f"git {' '.join(args)} failed in {cwd or WORKSPACE}:\n{(result.stderr or result.stdout).strip()}")
    return result.stdout.strip()


def git_ok(*args, cwd=None):
    result = subprocess.run(['git', *args], cwd=str(cwd or WORKSPACE), capture_output=True, text=True)
    return result.returncode == 0


def rev(repo, revision):
    """The commit a revision names in a local repository."""
    if not (Path(repo) / '.git').exists():
        fail(f'not a git repository: {repo}')
    result = subprocess.run(['git', 'rev-parse', '--verify', f'{revision}^{{commit}}'],
                            cwd=str(repo), capture_output=True, text=True)
    if result.returncode != 0:
        fail(f'{revision} is not a revision in {repo}:\n{result.stderr.strip()}')
    return result.stdout.strip()


def has_commit(repo, commit):
    return (Path(repo) / '.git').exists() and git_ok('cat-file', '-e', f'{commit}^{{commit}}', cwd=repo)


# --- recipe ----------------------------------------------------------------


def load_recipe(path=RECIPE):
    try:
        return json.loads(Path(path).read_text(encoding='utf-8'))
    except FileNotFoundError:
        fail(f'no recipe at {path}')
    except json.JSONDecodeError as error:
        fail(f'{path} is not JSON: {error}')


def write_recipe(recipe, reason):
    """Snapshot the live recipe, then publish the new one atomically and check it."""
    previous = load_recipe()
    HISTORY.mkdir(parents=True, exist_ok=True)
    snapshot = HISTORY / f'{stamp()}-{slug(reason)}.json'
    snapshot.write_text(json.dumps(previous, indent=2) + '\n', encoding='utf-8')
    recipe.setdefault('rollback', {})
    recipe['rollback']['snapshot'] = relative(snapshot)
    temporary = RECIPE.with_name('.recipe.json.tmp')
    temporary.write_text(json.dumps(recipe, indent=2) + '\n', encoding='utf-8')
    os.replace(temporary, RECIPE)
    if load_recipe() != recipe:
        fail('the recipe did not read back as written')
    return snapshot


def slug(text):
    return re.sub(r'[^a-z0-9]+', '-', text.lower()).strip('-') or 'change'


def source_by_id(recipe, source_id):
    for source in recipe['sources']:
        if source['id'] == source_id:
            return source
    fail(f"no source {source_id} in the recipe's sources")


def local_source(source):
    local = source.get('local')
    if local and (expand(local) / '.git').exists():
        return expand(local)
    return None


def validate(recipe):
    """Structure and pins. Build blockers are inputs only this computer can supply."""
    errors, warnings, blockers = [], [], []

    if recipe.get('schema') != 1:
        errors.append('schema must be 1')
    if not isinstance(recipe.get('id'), str) or not recipe['id']:
        errors.append('id must be a name for this recipe')

    firmware = recipe.get('firmware') or {}
    profile = firmware.get('profile')
    if not profile or not (OPEN_XY / 'profiles' / f'{profile}.json').is_file():
        errors.append(f'firmware.profile must name a profile in open-xy/profiles ({profile!r})')
    if firmware.get('memory') not in ('standard', 'expanded'):
        errors.append('firmware.memory must be standard or expanded')
    if firmware.get('profiling') not in ('on', 'off'):
        errors.append('firmware.profiling must be on or off')
    if not isinstance(firmware.get('hot_code'), bool):
        errors.append('firmware.hot_code must be true or false')
    device_layout = (recipe.get('layout') or {}).get('device_layout')
    if device_layout and not expand(device_layout).is_file():
        errors.append(f'layout.device_layout is not a file: {device_layout}')
    stock_os = firmware.get('stock_os')
    if not stock_os or not str(stock_os).endswith('.ldr'):
        errors.append('firmware.stock_os must name the stock os.ldr outside every checkout')

    sdk = recipe.get('sdk') or {}
    if not sdk.get('repository'):
        errors.append('sdk.repository must name the SDK checkout')
    commit = sdk.get('commit')
    if not commit or not SHA.match(commit):
        errors.append('sdk.commit must be a full 40-digit commit')
    elif not has_commit(expand(sdk['repository']), commit):
        errors.append(f"SDK commit {commit[:12]} is not in {sdk['repository']}: fetch it first")

    source_ids = set()
    for source in recipe.get('sources') or []:
        if not source.get('id') or source['id'] in source_ids:
            errors.append(f"source id {source.get('id')!r} is missing or repeated")
        source_ids.add(source.get('id'))
        if not source.get('repository'):
            errors.append(f"source {source.get('id')!r} needs a repository")
        local = local_source(source)
        if source.get('local') and local is None:
            warnings.append(f"source {source['id']} has no local clone at {source['local']}; pins fetch from its repository")

    ids = []
    for kind in ('machines', 'extensions'):
        for entry in recipe.get(kind) or []:
            label = f"{kind[:-1]} {entry.get('id')!r}"
            if not entry.get('id'):
                errors.append(f'{label} needs an id')
            ids.append(entry.get('id'))
            if entry.get('source') not in source_ids:
                errors.append(f'{label} names unknown source {entry.get("source")!r}')
            if not entry.get('commit') or not SHA.match(entry['commit']):
                errors.append(f'{label} needs a full 40-digit commit')
            path = entry.get('path')
            if not path or Path(path).is_absolute() or '..' in Path(path).parts:
                errors.append(f'{label} needs a folder path inside its source')
            source = next((s for s in recipe['sources'] if s['id'] == entry.get('source')), None)
            if source and entry.get('commit') and SHA.match(entry['commit']):
                local = local_source(source)
                if local and not has_commit(local, entry['commit']):
                    warnings.append(f"{label} commit {entry['commit'][:12]} is not in {source['local']}; the build fetches it")
    for name in sorted({i for i in ids if ids.count(i) > 1}):
        errors.append(f'id {name!r} is listed twice')
    if not recipe.get('machines'):
        errors.append('the recipe selects no machines; a build needs at least one')

    if not expand(stock_os).is_file() if stock_os else True:
        blockers.append(f'stock os.ldr is not at {stock_os} (copy it from your OP-XY, OS 1.2.1)')
    toolchain = firmware.get('toolchain')
    if not toolchain or not (expand(toolchain) / 'bin').is_dir():
        blockers.append(f"Blackfin toolchain is not installed at {toolchain} (open-xy: python sdk.py toolchain fetch)")
    content = firmware.get('stock_content')
    if content and not (expand(content) / 'op1_factory.json').is_file():
        blockers.append(f'stock content has no op1_factory.json at {content}')

    return {'ok': not errors, 'errors': errors, 'warnings': warnings, 'build_blockers': blockers}


def merged(recipe, proposed):
    """A recipe with the proposed pins and membership, and every other setting kept."""
    if proposed.get('schema') != 1:
        fail('the proposed recipe is not schema 1')
    result = json.loads(json.dumps(recipe))
    changes = []
    if proposed['sdk'].get('commit') and proposed['sdk']['commit'] != result['sdk'].get('commit'):
        changes.append(f"sdk {result['sdk'].get('commit') or 'unpinned'} -> {proposed['sdk']['commit']}")
        result['sdk']['commit'] = proposed['sdk']['commit']
        result['sdk']['ref'] = proposed['sdk'].get('ref') or result['sdk'].get('ref')
    known = {source['id']: source for source in result['sources']}
    for source in proposed.get('sources') or []:
        if source['id'] in known:
            known[source['id']].update(source)
        else:
            result['sources'].append(source)
            known[source['id']] = source
            changes.append(f"source {source['id']} added")
    for kind in ('machines', 'extensions'):
        before = {entry['id']: entry['commit'] for entry in result[kind]}
        for entry in proposed[kind]:
            if entry['id'] not in before:
                changes.append(f"{kind[:-1]} {entry['id']} added")
            elif before[entry['id']] != entry['commit']:
                changes.append(f"{kind[:-1]} {entry['id']} {before[entry['id']][:12]} -> {entry['commit'][:12]}")
        for name in sorted(set(before) - {entry['id'] for entry in proposed[kind]}):
            changes.append(f'{kind[:-1]} {name} removed')
        result[kind] = proposed[kind]
    return result, changes


def pins(recipe):
    """Every pin the recipe selects, in build order."""
    rows = [('sdk', 'sdk', recipe['sdk'].get('commit'), recipe['sdk'].get('repository'))]
    for kind in ('machines', 'extensions'):
        for entry in recipe.get(kind) or []:
            rows.append((kind[:-1], entry['id'], entry['commit'], entry.get('source')))
    return rows


# --- checkouts -------------------------------------------------------------


def ensure_checkout(source, commit):
    """A clean tree of one pinned commit, under sources/."""
    SOURCES.mkdir(parents=True, exist_ok=True)
    folder = SOURCES / f"{slug(source['id'])}-{commit[:12]}"
    if (folder / '.git').exists():
        head = git('rev-parse', 'HEAD', cwd=folder, check=False)
        if head != commit:
            fail(f'{folder} is at {head[:12]}, not {commit[:12]}; delete it and build again')
        return folder
    local = local_source(source)
    partial = folder.with_name(folder.name + '.partial')
    shutil.rmtree(partial, ignore_errors=True)
    if local and has_commit(local, commit):
        git('clone', '--quiet', '--no-checkout', '--local', str(local), str(partial))
        git('-c', 'advice.detachedHead=false', 'checkout', '--quiet', '--detach', commit, cwd=partial)
    else:
        partial.mkdir(parents=True)
        git('init', '--quiet', cwd=partial)
        if not git_ok('fetch', '--quiet', '--depth', '1', source['repository'], commit, cwd=partial):
            fail(f"{source['repository']} has no commit {commit[:12]}")
        git('-c', 'advice.detachedHead=false', 'checkout', '--quiet', 'FETCH_HEAD', cwd=partial)
    if git('rev-parse', 'HEAD', cwd=partial, check=False) != commit:
        fail(f'{source["id"]} checked out at another commit than {commit[:12]}')
    partial.rename(folder)
    return folder


def sdk_python():
    """The interpreter for sdk.py: 3.11 or later."""
    for candidate in (Path(sys.executable), OPEN_XY / '.venv' / 'bin' / 'python'):
        if candidate.is_file():
            result = subprocess.run([str(candidate), '-c', 'import sys; print(sys.version_info[0], sys.version_info[1])'],
                                    capture_output=True, text=True)
            if result.returncode == 0:
                major, minor = (int(n) for n in result.stdout.split())
                if (major, minor) >= (3, 11):
                    return str(candidate)
    fail('sdk.py needs Python 3.11 or later; use open-xy/.venv/bin/python as this command\'s interpreter')


# --- recipe commands -------------------------------------------------------


def cmd_recipe_show(args):
    recipe = load_recipe(args.recipe or RECIPE)
    if args.json:
        say(json.dumps(recipe, indent=2))
        return
    firmware = recipe['firmware']
    say(f"recipe       {recipe['id']}")
    say(f"firmware     {firmware['profile']} ({firmware['version']}), memory {firmware['memory']}, profiling {firmware['profiling']}")
    say(f"stock os     {firmware['stock_os']}")
    say(f"sdk          {recipe['sdk'].get('commit') or '(unpinned)'}  [{recipe['sdk'].get('ref')}]")
    for kind in ('machines', 'extensions'):
        for entry in recipe[kind]:
            say(f"{kind[:-1]:<12} {entry['id']}  {entry['commit'][:12]}  {entry['path']}")
    layout = recipe.get('layout') or {}
    say(f"layout       from {layout.get('previous_package') or layout.get('device_layout') or 'nothing: machines get new numbers'}")
    say(f"rollback     {((recipe.get('rollback') or {}).get('snapshot')) or 'none'}")


def cmd_recipe_validate(args):
    recipe = load_recipe(args.recipe or RECIPE)
    report = validate(recipe)
    if args.json:
        say(json.dumps(report, indent=2))
    else:
        for warning in report['warnings']:
            say(f'WARN: {warning}')
        for blocker in report['build_blockers']:
            say(f'BLOCKED: {blocker}')
        for error in report['errors']:
            say(f'ERROR: {error}')
        say('PASS: recipe structure and pins' if report['ok'] else 'FAIL: recipe has errors')
    sys.exit(0 if report['ok'] else 1)


def cmd_recipe_pin(args):
    recipe = load_recipe()
    changes = []
    if args.sdk:
        commit = rev(expand(recipe['sdk']['repository']), args.sdk)
        if commit != recipe['sdk'].get('commit'):
            changes.append(f"sdk {recipe['sdk'].get('commit') or 'unpinned'} -> {commit}")
        recipe['sdk']['commit'] = commit
        if not SHA.match(args.sdk):
            recipe['sdk']['ref'] = args.sdk
    for kind in ('machines', 'extensions'):
        for value in getattr(args, kind[:-1]) or []:
            name, _, revision = value.partition('=')
            entry = next((e for e in recipe[kind] if e['id'] == name), None)
            if entry is None:
                fail(f'no {kind[:-1]} {name!r} in the recipe')
            source = source_by_id(recipe, entry['source'])
            local = local_source(source)
            if local is None:
                fail(f'clone {source["repository"]} to {source.get("local") or "a folder"} to pin a revision of {name}')
            commit = rev(local, revision)
            if commit != entry['commit']:
                changes.append(f'{name} {entry["commit"][:12]} -> {commit[:12]}')
            entry['commit'] = commit
    if not changes:
        say('PASS: the recipe already names these pins')
        return
    report = validate(recipe)
    if not report['ok']:
        fail('pinned recipe is not valid: ' + '; '.join(report['errors']))
    snapshot = write_recipe(recipe, 'pin')
    for change in changes:
        say(f'pin {change}')
    say(f'PASS: recipe updated; previous recipe kept at {relative(snapshot)}')


def cmd_recipe_promote(args):
    recipe = load_recipe()
    proposed = load_recipe(args.proposed)
    recipe, changes = merged(recipe, proposed)
    report = validate(recipe)
    if not report['ok']:
        fail('promoted recipe is not valid: ' + '; '.join(report['errors']))
    if not changes:
        say('PASS: the recipe already holds this proposal')
        return
    record = HISTORY / f'{stamp()}-promoted-{slug(args.name or "proposal")}.json'
    snapshot = write_recipe(recipe, f'promote-{args.name or "proposal"}')
    record.write_text(json.dumps({'promoted_at': now(), 'from': str(Path(args.proposed).resolve()),
                                  'previous_recipe': relative(snapshot), 'changes': changes}, indent=2) + '\n',
                      encoding='utf-8')
    for change in changes:
        say(f'promote {change}')
    say(f'PASS: promoted; record {relative(record)}')


# --- feature worktrees -----------------------------------------------------


def cmd_feature_new(args):
    if not re.match(r'^[A-Za-z0-9][A-Za-z0-9._/-]*$', args.name):
        fail('a feature name uses letters, digits, dot, dash and slash')
    folder = WORKTREES / slug(args.name)
    if folder.exists():
        fail(f'{relative(folder)} exists already')
    if args.fetch and not git_ok('fetch', 'origin', cwd=OPEN_XY):
        say('WARN: git fetch failed; branching from the commits this checkout has')
    base = rev(OPEN_XY, args.base)
    WORKTREES.mkdir(parents=True, exist_ok=True)
    git('worktree', 'add', '-b', args.name, str(folder), base, cwd=OPEN_XY)
    say(f'PASS: {args.name} at {base[:12]} in {relative(folder)}')
    say(f'  cd {relative(folder)}; the SDK and its checks run there as in open-xy')


def cmd_feature_list(args):
    say(git('worktree', 'list', cwd=OPEN_XY))


def cmd_feature_integrate(args):
    folder = WORKTREES / slug(args.name)
    if not (folder / '.git').exists():
        fail(f'no worktree at {relative(folder)}')
    branch = git('rev-parse', '--abbrev-ref', 'HEAD', cwd=folder)
    dirty = git('status', '--porcelain', cwd=folder)
    if dirty and not args.allow_dirty:
        fail(f'{branch} has unfinished changes; commit them first (nothing is reset here)')
    if args.fetch and not git_ok('fetch', 'origin', cwd=OPEN_XY):
        say('WARN: git fetch failed; integrating the commits this checkout has')
    target = rev(OPEN_XY, args.from_ref)
    if git_ok('merge-base', '--is-ancestor', target, 'HEAD', cwd=folder):
        say(f'PASS: {branch} already contains {args.from_ref} ({target[:12]})')
        return
    result = subprocess.run(['git', 'merge', '--no-edit', target], cwd=str(folder), capture_output=True, text=True)
    if result.returncode != 0:
        fail(f'merge stopped in {relative(folder)}; resolve it there and commit:\n{result.stdout.strip()}')
    say(f'PASS: {branch} now contains {args.from_ref} ({target[:12]})')


def cmd_contrib_check(args):
    """Upstream rules for a pull request from a feature worktree."""
    folder = WORKTREES / slug(args.name)
    if not (folder / '.git').exists():
        fail(f'no worktree at {relative(folder)}')
    branch = git('rev-parse', '--abbrev-ref', 'HEAD', cwd=folder)
    if branch in ('main', 'staging', 'HEAD'):
        fail(f'{branch} is not a feature branch; work goes on a branch of its own')
    if not args.no_fetch and not git_ok('fetch', 'origin', cwd=folder):
        say('WARN: git fetch failed; checking against the refs this checkout has')
    base_ref = args.base
    base = rev(OPEN_XY, f'origin/{base_ref}')
    if not git_ok('merge-base', '--is-ancestor', base, 'HEAD', cwd=folder):
        fail(f'{branch} does not contain origin/{base_ref} ({base[:12]}); run feature integrate first')
    ahead = int(git('rev-list', '--count', f'{base}..HEAD', cwd=folder) or 0)
    changed = [line for line in git('diff', '--name-only', f'{base}...HEAD', cwd=folder).splitlines() if line]
    if git('status', '--porcelain', cwd=folder):
        say('WARN: uncommitted changes stay out of the pull request')
    if not ahead or not changed:
        fail(f'{branch} has no commits that origin/{base_ref} lacks; nothing to propose yet')

    def some(paths):
        return ', '.join(paths[:10]) + (f' and {len(paths) - 10} more' if len(paths) > 10 else '')

    private = ('.ldr', '.tfw', '.zfw', '.bin', '.elf', '.map', '.zip', '.exe', '.dll', '.dmp', '.dump')
    forbidden = [path for path in changed
                 if path.lower().endswith(private)
                 or path.startswith(('local/', 'private/', 'build/', 'dist/', '.venv/', '.env'))
                 or path.split('/')[0] in ('node_modules',)
                 or os.path.basename(path) == '.env' or os.path.basename(path).startswith('.env.')]
    if forbidden:
        fail(f'{len(forbidden)} file(s) that never go upstream: ' + some(forbidden))

    catalog = {'catalog/machines.json', 'catalog/extensions.json'}
    if base_ref == 'main' and not set(changed) <= catalog:
        fail(f'main takes only catalog/machines.json and catalog/extensions.json from a submission, '
             f'or a release from staging. This branch changes {len(changed)} file(s) against main: '
             + some(changed) + '. Branch from origin/main for a catalog-only change, or propose '
             'against staging')
    if base_ref == 'staging' and set(changed) <= catalog:
        say('NOTE: a catalog-only change targets main (see docs/catalog.md#submit-a-machine)')

    say(f'branch    {branch}')
    say(f'base      origin/{base_ref} ({base[:12]})')
    say(f'commits   {ahead}')
    for path in changed:
        say(f'changed   {path}')
    say('NOTE: name the issue in the pull request ("Closes #<issue>"), and fill its '
        'Change and Checks sections, including the commands you ran')
    say(f'PASS: {branch} is ready to propose against {base_ref}')


# --- build and delivery ----------------------------------------------------


def sha256_of(path):
    digest = hashlib.sha256()
    with open(path, 'rb') as handle:
        for block in iter(lambda: handle.read(1 << 20), b''):
            digest.update(block)
    return digest.hexdigest()


def collection_file(recipe, folder, sdk):
    """The collection sdk.py build reads, with folders relative to it."""
    machines, extensions = [], []
    for kind, rows in (('machines', machines), ('extensions', extensions)):
        for entry in recipe[kind]:
            source = source_by_id(recipe, entry['source'])
            tree = ensure_checkout(source, entry['commit'])
            machine = tree / entry['path']
            marker = 'machine.json' if kind == 'machines' else 'extension.json'
            if not (machine / marker).is_file():
                fail(f"{entry['id']} has no {marker} at {entry['commit'][:12]}:{entry['path']}")
            rows.append({'path': os.path.relpath(machine, folder).replace(os.sep, '/')})
    value = {'schema': 1, 'machines': machines, 'extensions': extensions}
    if recipe['firmware'].get('hot_code'):
        plan = sdk / 'profiles' / f"{recipe['firmware']['profile']}-hot-code.json"
        if not plan.is_file():
            fail(f'the pinned SDK has no hot-code plan at {plan}')
        value['hot_code'] = os.path.relpath(plan, folder).replace(os.sep, '/')
    path = Path(folder) / 'collection.json'
    path.write_text(json.dumps(value, indent=2) + '\n', encoding='utf-8')
    return path


def build_command(recipe, sdk, collection, out):
    firmware = recipe['firmware']
    toolchain = expand(firmware['toolchain'])
    command = [sdk_python(), str(sdk / 'sdk.py'), 'build', '--out', str(out),
               '--stock-os', str(expand(firmware['stock_os'])),
               '--collection', str(collection),
               '--memory', firmware['memory'],
               '--profiling', firmware['profiling'],
               '--toolchain', str(toolchain / 'bin'),
               '--compiler', str(toolchain)]
    if firmware.get('stock_content'):
        command += ['--stock-content', str(expand(firmware['stock_content']))]
    layout = layout_file(recipe)
    if layout:
        command += ['--layout', str(layout)]
    return command


def layout_file(recipe):
    """The machine numbers a build keeps: its last delivery's, else the device's own."""
    layout = recipe.get('layout') or {}
    previous = layout.get('previous_package')
    if previous:
        path = expand(previous) / 'meta' / 'layout.json'
        if not path.is_file():
            fail(f'the recipe builds from {previous}, which has no meta/layout.json')
        return path
    if layout.get('device_layout'):
        path = expand(layout['device_layout'])
        if not path.is_file():
            fail(f'layout.device_layout is not a file: {layout["device_layout"]}')
        return path
    return None


def tree_state(tree):
    return (git('rev-parse', 'HEAD', cwd=tree, check=False), git('status', '--porcelain', cwd=tree, check=False))


def cmd_build(args):
    live = load_recipe()
    recipe, changes = (merged(live, load_recipe(args.proposed)) if args.proposed else (live, []))
    for change in changes:
        say(f'candidate {change}')
    report = validate(recipe)
    for warning in report['warnings']:
        say(f'WARN: {warning}')
    if not report['ok']:
        fail('recipe is not valid: ' + '; '.join(report['errors']))

    prefix = 'candidate' if args.proposed else slug(recipe['id'])
    delivery = args.id or f"{prefix}-{datetime.now().strftime('%Y%m%d-%H%M')}"
    out = BUILDS / delivery
    if out.exists():
        fail(f'delivery {delivery} exists; deliveries are never overwritten')

    sdk = ensure_checkout({'id': 'open-xy', 'repository': str(OPEN_XY), 'local': 'open-xy'},
                          recipe['sdk']['commit'])
    if git('status', '--porcelain', cwd=sdk):
        fail(f'{sdk} is not clean; a pinned tree must be exactly its commit')

    SCRATCH.mkdir(parents=True, exist_ok=True)
    scratch = SCRATCH / delivery
    shutil.rmtree(scratch, ignore_errors=True)
    scratch.mkdir(parents=True)
    collection = collection_file(recipe, scratch, sdk)
    candidate_out = scratch / 'build'
    command = build_command(recipe, sdk, collection, candidate_out)

    if args.plan:
        say(json.dumps({'delivery': delivery, 'sdk': recipe['sdk']['commit'],
                        'collection': str(collection), 'command': command,
                        'build_blockers': report['build_blockers']}, indent=2))
        say('PASS: plan only; nothing was built')
        return
    if report['build_blockers']:
        fail('this computer cannot build yet: ' + '; '.join(report['build_blockers']))

    trees = [sdk] + [ensure_checkout(source_by_id(recipe, entry['source']), entry['commit'])
                     for kind in ('machines', 'extensions') for entry in recipe[kind]]
    before = {str(tree): tree_state(tree) for tree in trees}
    say('build: ' + ' '.join(command))
    result = subprocess.run(command, cwd=str(sdk), capture_output=True, text=True)
    if result.returncode != 0:
        tail = (result.stderr or result.stdout).strip().splitlines()[-40:]
        fail('the build failed:\n' + '\n'.join(tail))
    changed_during = [relative(tree) for tree in trees if tree_state(tree) != before[str(tree)]]
    if changed_during:
        fail('a source changed while it compiled: ' + ', '.join(changed_during))

    candidate = candidate_out / 'candidate'
    if not (candidate / 'os.ldr').is_file():
        fail(f'the build wrote no candidate/os.ldr at {candidate_out}')

    (out / 'install').parent.mkdir(parents=True)
    shutil.copytree(candidate, out / 'install')
    (out / 'meta').mkdir()
    for name in ('manifest.json', 'layout.json', 'build.json', 'collection.json'):
        if (candidate_out / name).is_file():
            shutil.copy2(candidate_out / name, out / 'meta' / name)
    shutil.copy2(collection, out / 'collection.json')
    source = Path(args.proposed) if args.proposed else RECIPE
    shutil.copy2(source, out / 'recipe.json')
    recipe_digest = sha256_of(out / 'recipe.json')

    files = []
    for path in sorted(p for p in (out / 'install').rglob('*') if p.is_file()):
        files.append({'path': path.relative_to(out / 'install').as_posix(),
                      'sha256': sha256_of(path), 'bytes': path.stat().st_size})
    previous_delivery = (recipe.get('rollback') or {}).get('delivery')
    receipt = {
        'schema': 1,
        'delivery': delivery,
        'created': now(),
        'recipe': {'id': recipe['id'], 'sha256': recipe_digest, 'snapshot': 'recipe.json',
                   'promoted': not args.proposed,
                   'proposed_from': str(Path(args.proposed).resolve()) if args.proposed else None},
        'firmware': {'profile': recipe['firmware']['profile'],
                     'version': recipe['firmware']['version'],
                     'memory': recipe['firmware']['memory'],
                     'profiling': recipe['firmware']['profiling'],
                     'stock_sha256': sha256_of(expand(recipe['firmware']['stock_os'])),
                     'image_sha256': sha256_of(out / 'install' / 'os.ldr')},
        'pins': [{'kind': kind, 'id': name, 'commit': commit, 'source': source}
                 for kind, name, commit, source in pins(recipe)],
        'files': files,
        'tools': {'python': sdk_python(), 'toolchain': recipe['firmware']['toolchain']},
        'evidence': recipe.get('evidence') or [],
        'rollback': {'previous_delivery': previous_delivery,
                     'previous_recipe': (recipe.get('rollback') or {}).get('snapshot')},
        'device_tested': False,
        'note': 'Built and checked on this computer. Nothing was copied to an OP-XY.',
    }
    (out / 'receipt.json').write_text(json.dumps(receipt, indent=2) + '\n', encoding='utf-8')
    if args.proposed:
        say('NOTE: a candidate build leaves the recipe untouched, and its layout is not recorded')
    else:
        recipe['rollback'] = {'snapshot': (recipe.get('rollback') or {}).get('snapshot'),
                              'delivery': delivery}
        recipe['layout'] = {'previous_package': relative(out),
                            'device_layout': (recipe.get('layout') or {}).get('device_layout')}
        write_recipe(recipe, f'built-{delivery}')
    say(json.dumps({'delivery': delivery, 'image_sha256': receipt['firmware']['image_sha256'],
                    'files': len(files), 'install': relative(out / 'install'),
                    'receipt': relative(out / 'receipt.json')}, indent=2))
    say(f'PASS: delivered {delivery}; install from {relative(out / "install")}')
    say('Nothing was copied to the device.')
    if not args.proposed:
        say('The layout of this delivery is now the recipe\'s build layout.')


def cmd_deliveries_list(args):
    if not BUILDS.is_dir():
        say('no deliveries')
        return
    for folder in sorted(BUILDS.iterdir()):
        receipt_path = folder / 'receipt.json'
        if not receipt_path.is_file():
            continue
        receipt = json.loads(receipt_path.read_text(encoding='utf-8'))
        say(f"{receipt['delivery']:<32} {receipt['created']}  {receipt['firmware']['image_sha256'][:16]}  "
            f"{'device-tested' if receipt.get('device_tested') else 'not device-tested'}")


def cmd_deliveries_prune(args):
    if args.keep < 1:
        fail('--keep must be 1 or more')
    rows = []
    for folder in sorted(BUILDS.iterdir()) if BUILDS.is_dir() else []:
        receipt_path = folder / 'receipt.json'
        if receipt_path.is_file():
            rows.append((json.loads(receipt_path.read_text(encoding='utf-8'))['created'], folder))
    rows.sort(reverse=True)
    for _, folder in rows[args.keep:]:
        say(f'remove {relative(folder)}')
        if not args.dry_run:
            shutil.rmtree(folder)
    say(f'PASS: {len(rows) - args.keep if len(rows) > args.keep else 0} removed, {min(args.keep, len(rows))} kept')


# --- command line ----------------------------------------------------------


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest='command', required=True)

    recipe = commands.add_parser('recipe', help='the combined recipe')
    recipe_commands = recipe.add_subparsers(dest='recipe_command', required=True)
    show = recipe_commands.add_parser('show', help='print the recipe and its pins')
    show.add_argument('--json', action='store_true')
    show.add_argument('--recipe', metavar='FILE', help='another recipe, such as one under variants/')
    show.set_defaults(handler=cmd_recipe_show)
    check = recipe_commands.add_parser('validate', help='check structure, pins and build inputs')
    check.add_argument('--json', action='store_true')
    check.add_argument('--recipe', metavar='FILE', help='another recipe, such as one under variants/')
    check.set_defaults(handler=cmd_recipe_validate)
    pin = recipe_commands.add_parser('pin', help='point the recipe at revisions of this checkout')
    pin.add_argument('--sdk', metavar='REV')
    pin.add_argument('--machine', action='append', metavar='ID=REV')
    pin.add_argument('--extension', action='append', metavar='ID=REV')
    pin.set_defaults(handler=cmd_recipe_pin)
    promote = recipe_commands.add_parser('promote', help='take the pins of a proposed recipe')
    promote.add_argument('--from', dest='proposed', required=True, metavar='RECIPE')
    promote.add_argument('--name', help='what this promotion is')
    promote.set_defaults(handler=cmd_recipe_promote)

    feature = commands.add_parser('feature', help='feature worktrees of the SDK checkout')
    feature_commands = feature.add_subparsers(dest='feature_command', required=True)
    new = feature_commands.add_parser('new', help='a branch and worktree from the shared baseline')
    new.add_argument('name')
    new.add_argument('--base', default='origin/staging')
    new.add_argument('--fetch', action='store_true', help='fetch origin first')
    new.set_defaults(handler=cmd_feature_new)
    feature_commands.add_parser('list', help='worktrees').set_defaults(handler=cmd_feature_list)
    integrate = feature_commands.add_parser('integrate', help='bring the shared baseline into a feature')
    integrate.add_argument('name')
    integrate.add_argument('--from', dest='from_ref', default='origin/staging')
    integrate.add_argument('--fetch', action='store_true')
    integrate.add_argument('--allow-dirty', action='store_true')
    integrate.set_defaults(handler=cmd_feature_integrate)

    contrib = commands.add_parser('contrib', help='upstream pull request rules')
    contrib_commands = contrib.add_subparsers(dest='contrib_command', required=True)
    contrib_check = contrib_commands.add_parser('check', help='check a feature branch before proposing it')
    contrib_check.add_argument('name')
    contrib_check.add_argument('--base', default='staging', choices=('staging', 'main'))
    contrib_check.add_argument('--no-fetch', action='store_true')
    contrib_check.set_defaults(handler=cmd_contrib_check)

    build = commands.add_parser('build', help='build and deliver the recipe')
    build.add_argument('--plan', action='store_true', help='print the pins and command; build nothing')
    build.add_argument('--id', help='delivery name (default: recipe id and the time)')
    build.add_argument('--proposed', metavar='RECIPE',
                       help='build an unpromoted checkpoint from a proposed recipe; the recipe stays as it is')
    build.set_defaults(handler=cmd_build)

    deliveries = commands.add_parser('deliveries', help='what this computer built')
    delivery_commands = deliveries.add_subparsers(dest='deliveries_command', required=True)
    delivery_commands.add_parser('list').set_defaults(handler=cmd_deliveries_list)
    prune = delivery_commands.add_parser('prune', help='remove old delivery packages, never the newest')
    prune.add_argument('--keep', type=int, default=2)
    prune.add_argument('--dry-run', action='store_true')
    prune.set_defaults(handler=cmd_deliveries_prune)

    args = parser.parse_args()
    try:
        args.handler(args)
    except Fail as error:
        say(f'FAIL: {error}')
        sys.exit(1)


if __name__ == '__main__':
    main()
