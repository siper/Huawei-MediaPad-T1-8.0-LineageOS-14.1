#!/system/bin/sh

LEDS=/sys/class/leds
USB=/sys/class/power_supply/usb/online
BAT=/sys/class/power_supply/battery/status

while [ ! -e "$LEDS/red/brightness" ]; do
    sleep 1
done

while true; do
    online=$(cat "$USB" 2>/dev/null)
    status=$(cat "$BAT" 2>/dev/null)

    red=0
    green=0
    if [ "$online" = "1" ]; then
        if [ "$status" = "Full" ]; then
            green=1
        else
            red=1
        fi
    fi

    echo "$red" > "$LEDS/red/brightness"
    echo "$green" > "$LEDS/green/brightness"
    echo 0 > "$LEDS/blue/brightness"
    sleep 5
done
