#!/usr/bin/env bash
set -euo pipefail

# Pastikan cplus ada di PATH
command -v cplus >/dev/null 2>&1 || { echo "Error: cplus tidak ditemukan di PATH"; exit 1; }

echo "1) Cek sintaks argparse.cp & example/example.cp..."
cplus --check argparse.cp
cplus --check example/example.cp

echo "2) Tes --help..."
cplus example/example.cp --help | grep -q "Opsi:"

echo "3) Tes parsing normal & short flag..."
out=$(cplus example/example.cp -p 8080 -v halo dunia)
echo "$out" | grep -q "Host: 127.0.0.1"
echo "$out" | grep -q "Port: 8080"
echo "$out" | grep -q "Verbose: true"

echo "4) Tes format --flag=nilai..."
out=$(cplus example/example.cp --port=3000 --host=0.0.0.0)
echo "$out" | grep -q "Host: 0.0.0.0"
echo "$out" | grep -q "Port: 3000"

echo "5) Tes error: int tidak valid..."
if cplus example/example.cp --port abc >/dev/null 2>&1; then
  echo "FAIL: harusnya error untuk --port abc"
  exit 1
fi

echo "6) Tes error: flag wajib tidak diisi..."
if cplus example/example.cp --host 127.0.0.1 >/dev/null 2>&1; then
  echo "FAIL: harusnya error karena --port wajib"
  exit 1
fi

echo "Semua tes lulus!"

