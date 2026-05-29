#!/usr/bin/env bash
# SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
# SPDX-License-Identifier: AGPL-3.0-or-later
#
# Generates minimal valid EPUB2 fixtures for tests.
# Run once; output files are committed as binary fixtures.

set -euo pipefail

OUT_DIR="$(dirname "$0")/fixtures"
mkdir -p "$OUT_DIR"

make_epub() {
    local name="$1"
    local title="$2"
    local author="$3"
    local tmp
    tmp=$(mktemp -d)

    mkdir -p "$tmp/META-INF" "$tmp/OEBPS"

    printf 'application/epub+zip' > "$tmp/mimetype"

    cat > "$tmp/META-INF/container.xml" <<'XML'
<?xml version="1.0" encoding="UTF-8"?>
<container version="1.0" xmlns="urn:oasis:names:tc:opendocument:xmlns:container">
  <rootfiles>
    <rootfile full-path="OEBPS/content.opf" media-type="application/oebps-package+xml"/>
  </rootfiles>
</container>
XML

    cat > "$tmp/OEBPS/content.opf" <<XML
<?xml version="1.0" encoding="UTF-8"?>
<package xmlns="http://www.idpf.org/2007/opf" version="2.0" unique-identifier="bookid">
  <metadata xmlns:dc="http://purl.org/dc/elements/1.1/">
    <dc:title>${title}</dc:title>
    <dc:creator>${author}</dc:creator>
    <dc:language>en</dc:language>
    <dc:identifier id="bookid">urn:uuid:${name}</dc:identifier>
  </metadata>
  <manifest>
    <item id="ncx" href="toc.ncx" media-type="application/x-dtbncx+xml"/>
    <item id="chapter1" href="chapter1.xhtml" media-type="application/xhtml+xml"/>
  </manifest>
  <spine toc="ncx">
    <itemref idref="chapter1"/>
  </spine>
</package>
XML

    cat > "$tmp/OEBPS/toc.ncx" <<XML
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE ncx PUBLIC "-//NISO//DTD ncx 2005-1//EN" "http://www.daisy.org/z3986/2005/ncx-2005-1.dtd">
<ncx xmlns="http://www.daisy.org/z3986/2005/ncx/" version="2005-1">
  <head>
    <meta name="dtb:uid" content="urn:uuid:${name}"/>
    <meta name="dtb:depth" content="1"/>
    <meta name="dtb:totalPageCount" content="0"/>
    <meta name="dtb:maxPageNumber" content="0"/>
  </head>
  <docTitle><text>${title}</text></docTitle>
  <navMap>
    <navPoint id="np1" playOrder="1">
      <navLabel><text>Chapter 1</text></navLabel>
      <content src="chapter1.xhtml"/>
    </navPoint>
  </navMap>
</ncx>
XML

    cat > "$tmp/OEBPS/chapter1.xhtml" <<XML
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.1//EN" "http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd">
<html xmlns="http://www.w3.org/1999/xhtml">
  <head><title>${title}</title></head>
  <body><h1>${title}</h1><p>Test content by ${author}.</p></body>
</html>
XML

    local out="$OUT_DIR/${name}.epub"
    (cd "$tmp" && \
        zip -X0 "$out" mimetype && \
        zip -r9 "$out" META-INF OEBPS)
    rm -rf "$tmp"
    echo "Created $out"
}

make_epub "fixture_a" "Test Book Alpha" "Author One"
make_epub "fixture_b" "Test Book Beta" "Author Two"
