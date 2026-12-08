cd ${BSIM_OUT_PATH}/bin
pkill -f "bs_hid_router|bs_ble_kbd|bs_pc_host|bs_2G4_phy_v1" || true
SESSION="router_ok_$(date +%s)"

./bs_hid_router -s=${SESSION} -d=0 &
./bs_ble_kbd    -s=${SESSION} -d=1 &
./bs_pc_host    -s=${SESSION} -d=2 -start_offset=3e6 &
./bs_pc_host    -s=${SESSION} -d=3 -start_offset=5e6 &
./bs_pc_host    -s=${SESSION} -d=4 -start_offset=7e6 &
./bs_2G4_phy_v1 -s=${SESSION} -D=5 -sim_length=25e6