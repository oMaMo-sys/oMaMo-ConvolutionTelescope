#!/usr/bin/env bash
# Wait for the CI result of the current commit and print a short report.
# Usage: scripts/ci-wait.sh [max-minutes]   (default 9, fits one tool call; run again if it says WAITING)
# Prints one of:
#   the CI report (result: success|failure ...)
#   INFRA: <reason>   -> GitHub-side problem (no runner, cancelled). Not a code bug: re-push, don't "fix" code.
#   WAITING (<status>) -> still queued or running
set -u
REPO="oMaMo-sys/oMaMo-ConvolutionTelescope"
BR=$(git branch --show-current | tr '/' '_')
SHA=$(git rev-parse HEAD)
END=$((SECONDS + ${1:-9} * 60))

while :; do
  if git fetch -q origin ci-logs 2>/dev/null && git show FETCH_HEAD:"$BR/latest.md" 2>/dev/null | grep -q "$SHA"; then
    git show FETCH_HEAD:"$BR/latest.md"
    exit 0
  fi
  RUN=$(curl -s "https://api.github.com/repos/$REPO/actions/runs?head_sha=$SHA&per_page=1")
  STATUS=$(echo "$RUN" | python3 -c "import sys,json;r=json.load(sys.stdin).get('workflow_runs',[]);print(r[0]['status']+' '+str(r[0]['conclusion']) if r else 'not-started')" 2>/dev/null)
  case "$STATUS" in
    "completed cancelled"|"completed failure"|"completed timed_out"|"completed startup_failure")
      # Finished without a report: the job never ran our steps
      sleep 20
      git fetch -q origin ci-logs 2>/dev/null && git show FETCH_HEAD:"$BR/latest.md" 2>/dev/null | grep -q "$SHA" && { git show FETCH_HEAD:"$BR/latest.md"; exit 0; }
      JOBS=$(echo "$RUN" | python3 -c "import sys,json;print(json.load(sys.stdin)['workflow_runs'][0]['jobs_url'])")
      JID=$(curl -s "$JOBS" | python3 -c "import sys,json;print(json.load(sys.stdin)['jobs'][0]['id'])")
      echo "INFRA: $STATUS: $(curl -s "https://api.github.com/repos/$REPO/check-runs/$JID/annotations" | python3 -c "import sys,json;print(' | '.join(a['message'][:150] for a in json.load(sys.stdin)))")"
      exit 2 ;;
  esac
  [ $SECONDS -ge $END ] && { echo "WAITING ($STATUS)"; exit 1; }
  sleep 45
done
