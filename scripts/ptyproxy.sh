#!/bin/sh

HOST_DEV=/tmp/tty.host
PET_DEV=/tmp/tty.pet

printf "Host device is %s; PET device is %s\n" "$HOST_DEV" "$PET_DEV"
socat -dd "$@" pty,raw,echo=0,link="$HOST_DEV" pty,raw,echo=0,link="$PET_DEV"
