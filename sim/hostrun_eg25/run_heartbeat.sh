#!/bin/bash
# 仅执行真实 AT 解析/心跳格式器；不验证完整 Roamlink 状态机。
set -eu
cd "$(dirname "$0")"
OUT=${1:-../../samples/sim/hostrun_eg25}
mkdir -p "$OUT"
make driver fakemodem.so >/dev/null
make -C ../hostrun fastclock.so >/dev/null
run() {
    local name=$1
    shift
    env LD_PRELOAD="$PWD/fakemodem.so:$PWD/../hostrun/fastclock.so" \
        SIM_TIME_SCALE=20 SIM_HEARTBEAT_ROAMLINK=1 "$@" ./driver 120 \
        > "$OUT/$name.log" 2> "$OUT/$name.stderr"
}
run eg25_roamlink_sinr SIM_QENG_SINR=11
run eg25_roamlink_query_failed SIM_QENG_ERROR=1
run eg25_roamlink_query_timeout SIM_QENG_DROP=1
