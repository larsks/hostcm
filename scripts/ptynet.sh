#!/bin/sh

PORT=25232

printf "HOSTCM listening on port %s\n" "$PORT"
exec socat -dd "$@" TCP-LISTEN:"$PORT",reuseaddr,fork EXEC:"./hostcm -l -d ./files",pty,raw,echo=0,setsid
