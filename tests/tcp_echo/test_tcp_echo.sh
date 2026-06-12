sudo picotool info
sudo picotool load ../../build/tests/tcp_echo/echo_test.bin
sudo picotool reboot

sleep 3

python tcp_echo.py
