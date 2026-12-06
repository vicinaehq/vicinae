#!/usr/bin/env python3
"""Carry translations over when user-visible strings move to another class or QML file.

Qt keys a translation on its context (the class or QML file a string lives in), so a string that moves
loses its translations. This moves the catalog entries OLD_CONTEXT no longer holds to the contexts that
hold them now:

    scripts/move-translations.py SnippetFormViewHost SnippetFormView SnippetService

lupdate tells where every string lives today (it is run into a temporary file, the catalogs are only
changed by the moves). An entry goes to each NEW_CONTEXT that holds its text and has no entry for it
yet. Entries that none of them holds are left in place and reported. Locations of the moved entries are
dropped, the next `make update-translations` writes them again.
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
from html import unescape
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CATALOGS = ROOT / 'src/server/translations'
SOURCES = ('src/server/src', 'src/lib/markdown-editor')
CONTEXT = re.compile(r'<context>\n    <name>(.*?)</name>\n(.*?)</context>\n', re.S)
MESSAGE = re.compile(r'    <message.*?</message>\n', re.S)
SOURCE = re.compile(r'<source>(.*?)</source>', re.S)
LOCATION = re.compile(r' *<location [^>]*/>\n')


def lupdate():
    names = (os.environ.get('LUPDATE'), 'lupdate', 'lupdate6', 'lupdate-qt6', '/usr/lib64/qt6/bin/lupdate',
             '/usr/lib/qt6/bin/lupdate')
    tool = next((found for name in names if name and (found := shutil.which(name))), None)
    if not tool:
        sys.exit('lupdate not found: put it in PATH or set LUPDATE')
    return tool


def current_strings():
    """The texts each context holds in the source tree, as lupdate sees them."""
    with tempfile.TemporaryDirectory() as scratch:
        catalog = Path(scratch) / 'current.ts'
        subprocess.run([lupdate(), '-recursive', *SOURCES, '-extensions', 'cpp,hpp,mm,qml', '-locations', 'none',
                        '-ts', str(catalog)], cwd=ROOT, check=True, capture_output=True)
        content = catalog.read_text(encoding='utf-8')
    return {m.group(1): {unescape(s) for s in SOURCE.findall(m.group(2))}
            for m in re.finditer(r'<context>\s*<name>(.*?)</name>(.*?)</context>', content, re.S)}


def move(catalog, old, new, strings):
    content = catalog.read_text(encoding='utf-8')
    contexts = {m.group(1): m for m in CONTEXT.finditer(content)}
    if old not in contexts:
        return 0, []

    known = {name: {unescape(s) for s in SOURCE.findall(m.group(2))} for name, m in contexts.items()}
    moved, kept, left = {name: [] for name in new}, [], []
    count = 0
    for message in MESSAGE.findall(contexts[old].group(2)):
        text = unescape(SOURCE.search(message).group(1))
        if text in strings.get(old, ()):
            kept.append(message)
            continue
        holders = [name for name in new if text in strings.get(name, ())]
        if not holders:
            kept.append(message)
            left.append(text)
            continue
        count += 1
        for name in holders:
            if text not in known.get(name, ()):
                moved[name].append(LOCATION.sub('', message))

    def rewrite(match):
        name, body = match.group(1), match.group(2)
        if name == old:
            return f'<context>\n    <name>{name}</name>\n{"".join(kept)}</context>\n' if kept else ''
        return f'<context>\n    <name>{name}</name>\n{body}{"".join(moved.pop(name, []))}</context>\n'

    content = CONTEXT.sub(rewrite, content)
    created = ''.join(f'<context>\n    <name>{name}</name>\n{"".join(messages)}</context>\n'
                      for name, messages in moved.items() if messages)
    catalog.write_text(content.replace('</TS>', created + '</TS>'), encoding='utf-8')
    return count, left


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)

    old, new = sys.argv[1], list(dict.fromkeys(sys.argv[2:]))
    strings = current_strings()
    for name in new:
        if name not in strings:
            print(f'warning: no string found in context {name}')

    for catalog in sorted(CATALOGS.glob('*.ts')):
        count, left = move(catalog, old, new, strings)
        note = f', left in {old}: {left}' if left else ''
        print(f'{catalog.name}: moved {count}{note}')


if __name__ == '__main__':
    main()
