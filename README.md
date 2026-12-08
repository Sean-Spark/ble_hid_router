nRF52840 Pure BLE Dual-Role HID Router. It connects BLE keyboard/mouse on one side, links up to 3 PCs on the other side, and switches output channels via physical keys or keyboard hotkey.

build
```
source ~/venv/zephyr-venv/bin/activate
west build -p --no-sysbuild -b nrf52_bsim/native -d build_router .

west build -p --no-sysbuild -b nrf52_bsim/native -d build_kbd $HOME/nRF_Connect_SDK/nrf/samples/bluetooth/peripheral_hids_keyboard -- \
  -DCONFIG_BT_LL_SW_SPLIT=y \
  -DDTC_OVERLAY_FILE=$(pwd)/boards/bsim_ll_sw.overlay \
  -DCONFIG_BT_MAX_CONN=1 \
  -DCONFIG_BT_MAX_PAIRED=1 \
  -DCONFIG_BT_HIDS_MAX_CLIENT_COUNT=1
 
west build -p --no-sysbuild -b nrf52_bsim/native -d build_pc $HOME/nRF_Connect_SDK/nrf/samples/bluetooth/central_hids -- \
  -DCONFIG_BT_LL_SW_SPLIT=y  \
  -DDTC_OVERLAY_FILE=$(pwd)/boards//bsim_ll_sw.overlay
```  

sim deploy

```
cp build_router/zephyr/zephyr.exe ${BSIM_OUT_PATH}/bin/bs_hid_router
cp build_kbd/zephyr/zephyr.exe ${BSIM_OUT_PATH}/bin/bs_ble_kbd
cp build_pc/zephyr/zephyr.exe ${BSIM_OUT_PATH}/bin/bs_pc_host
```

run sim
```
run_sim.sh
```