# SPDX-License-Identifier: Apache-2.0

board_runner_args(openocd
  --target-handle=_CHIPNAME.cpu0
  "--config=interface/cmsis-dap.cfg"
  "--config=target/stm32h7x.cfg"
)

include(${ZEPHYR_BASE}/boards/common/openocd-stm32.board.cmake)
