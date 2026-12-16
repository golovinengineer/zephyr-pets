/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <SEGGER_RTT.h>

LOG_MODULE_REGISTER(app_rtt, LOG_LEVEL_INF);

#define TICKS_CHANNEL 1
#define TICK_MS 100
#define TICKS_PER_HEARTBEAT 10

static char ticks_buf[1024];

int main(void)
{
	/* Skip rather than block when no host reads the channel. */
	SEGGER_RTT_ConfigUpBuffer(TICKS_CHANNEL, "Ticks", ticks_buf, sizeof(ticks_buf),
				  SEGGER_RTT_MODE_NO_BLOCK_SKIP);

	for (uint32_t n = 0;; n++) {
		char line[24];
		int len = snprintf(line, sizeof(line), "tick %u\n", n);

		SEGGER_RTT_Write(TICKS_CHANNEL, line, len);
		if (n % TICKS_PER_HEARTBEAT == 0) {
			LOG_INF("heartbeat %u", n / TICKS_PER_HEARTBEAT);
		}
		k_msleep(TICK_MS);
	}
	return 0;
}
