#!/bin/bash
# Times LogLens against awk on the same file.
#
# Usage:
#   python3 scripts/generate_logs.py --lines 10000000 --seed 1 > big.log
#   scripts/bench.sh big.log

set -e

FILE="${1:-big.log}"
LOGLENS="${LOGLENS:-./build/loglens}"

if [ ! -f "$FILE" ]; then
  echo "File not found: $FILE"
  exit 1
fi

echo "File: $FILE ($(du -h "$FILE" | cut -f1))"

# Read the file once so every run starts with it in the page cache.
cat "$FILE" > /dev/null

# Prints the wall clock seconds a command took.
timeit() {
  local start end
  start=$(python3 -c 'import time; print(time.time())')
  "$@" > /dev/null
  end=$(python3 -c 'import time; print(time.time())')
  python3 -c "print('%.2f' % ($end - $start))"
}

echo "Count 500 errors:"
echo "  loglens  $(timeit "$LOGLENS" "$FILE" --status 500) s"
echo "  awk      $(timeit sh -c "awk '\$9 == 500' '$FILE' | wc -l") s"

echo "Top 10 IPs:"
echo "  loglens  $(timeit "$LOGLENS" "$FILE" --top 10) s"
echo "  awk      $(timeit sh -c "awk '{print \$1}' '$FILE' | sort | uniq -c | sort -rn | head -10") s"
