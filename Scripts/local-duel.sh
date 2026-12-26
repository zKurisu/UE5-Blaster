#!/usr/bin/env bash
set -euo pipefail

project=$(cd -- "$(dirname -- "$0")/.." && pwd)
engine=${UE_ROOT:-$HOME/Do/0_UE5}
editor="$engine/Engine/Binaries/Linux/UnrealEditor"
logs="$project/Saved/Logs/LocalDuel"
if [[ $# -gt 1 || ( $# == 1 && $1 != --auto ) ]]; then
    echo '用法：./Scripts/local-duel.sh [--auto]' >&2
    exit 2
fi
mkdir -p "$logs"
if [[ ! -x "$editor" ]]; then
    echo '请将 UE_ROOT 设置为 UE 5.9 安装根目录。' >&2
    exit 1
fi
exec 9>"$logs/duel.lock"
flock -n 9 || { echo '双人测试已经在运行。' >&2; exit 1; }
if ss -H -lun 'sport = :7777' | grep -q .; then
    echo 'UDP 7777 已占用，请先退出上一次测试。' >&2
    exit 1
fi
"$engine/Engine/Build/BatchFiles/Linux/Build.sh" BlasterEditor Linux Development \
    -Project="$project/Blaster.uproject" -MaxParallelActions=2 -NoHotReloadFromIDE

options=("$project/Blaster.uproject" /Game/Maps/GameStartupMap -game -LocalDuel -NoSteam
    -ini:Engine:[OnlineSubsystem]:DefaultPlatformService=NULL -port=7777 -MULTIHOME=127.0.0.1
    -windowed -ForceRes -ResX=800 -ResY=450 -WinY=90 -NoSplash -NoSound -NoVSync
    -NoRayTracing -NoScreenMessages -NoSaveConfig -unattended
    -ini:Game:[/Script/EngineSettings.GeneralProjectSettings]:bAllowWindowResize=False
    -ini:EditorPerProjectUserSettings:[/Script/ModelContextProtocol.ModelContextProtocolSettings]:bAutoStartServer=False
    '-ExecCmds=sg.ViewDistanceQuality 1,sg.AntiAliasingQuality 1,sg.ShadowQuality 0,sg.GlobalIlluminationQuality 0,sg.ReflectionQuality 0,sg.PostProcessQuality 0,sg.TextureQuality 0,sg.EffectsQuality 0,sg.FoliageQuality 0,sg.ShadingQuality 0,r.Streaming.PoolSize 192,r.Streaming.MaxTempMemoryAllowed 24,r.ScreenPercentage 80,r.AntiAliasingMethod 1,r.MotionBlurQuality 0,r.Nanite 0,t.MaxFPS 30,t.IdleWhenNotForeground 0')
pids=()
cleanup() {
    for pid in "${pids[@]}"; do
        kill -TERM "$pid" 2>/dev/null || true
    done
    wait || true
}
trap cleanup EXIT
trap 'exit 130' INT TERM
for role in Host Join; do
    action=()
    ready='Blaster: startup menu ready'
    if [[ ${1:-} == --auto ]]; then
        action=("-Duel$role")
        if [[ $role == Host ]]; then ready='Blaster: Lobby 1/2'; fi
    fi
    position=20
    if [[ $role == Join ]]; then position=850; fi
    log="$logs/$role.log"
    : > "$log"
    "$editor" "${options[@]}" "${action[@]}" -WinX="$position" -AbsLog="$log" > "$logs/$role.stdout" 2>&1 &
    pid=$!
    pids+=("$pid")
    echo "$role: PID=$pid  $log"
    deadline=$((SECONDS + 300))
    until grep -q "$ready" "$log"; do
        if ! kill -0 "$pid" 2>/dev/null || (( SECONDS >= deadline )); then
            tail -20 "$log" "$logs/$role.stdout" >&2
            exit 1
        fi
        sleep 1
    done
done
if [[ ${1:-} == --auto ]]; then
    echo '自动加入已启用。满 2 人后 5 秒进入 Blaster。Ctrl+C 关闭两个窗口。'
else
    echo '左窗点 Host，等大厅显示 1/2 后右窗点 Join。满 2 人后 5 秒进入 Blaster。Ctrl+C 关闭两个窗口。'
fi
wait -n "${pids[@]}"
