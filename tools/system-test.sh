#!/usr/bin/env bash
# System test: runs the finished program against a local test server. Instead
# of the weather service, the server delivers the recorded response from
# test/server/v1/forecast. The result therefore depends neither on the weather
# nor on whether the service can be reached.
#
# Usage: tools/system-test.sh <program>
set -euo pipefail

PROGRAM="${1:?Usage: tools/system-test.sh <program>}"
PORT=8765

python3 -m http.server "$PORT" --bind 127.0.0.1 --directory test/server \
    > /dev/null 2>&1 &
SERVER_PID=$!
trap 'kill "$SERVER_PID" 2> /dev/null || true' EXIT

# Wait until the test server accepts connections (at most 5 seconds)
for _ in $(seq 1 50); do
    if (exec 3<> "/dev/tcp/127.0.0.1/$PORT") 2> /dev/null; then
        break
    fi
    sleep 0.1
done

OUTPUT=$(OPEN_METEO_URL="http://127.0.0.1:$PORT" "$PROGRAM")
echo "$OUTPUT"

# The values from the recorded response are expected
check() {
    if ! grep -q -- "$1" <<< "$OUTPUT"; then
        echo "ERROR: the output does not contain: $1"
        exit 1
    fi
}
check "^Current:  no ice warning$"
check "^Received: 6.5 n/a 5.0 7.0 degC$"
check "^Forecast: "
check "^Display:  "
echo "System test passed"
