/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/random/random.h>

static void print_hex(const uint8_t *buf, size_t len)
{
	for (size_t i = 0; i < len; i++) {
		printf("%02X", buf[i]);
		if (i + 1 < len) {
			printf(" ");
		}
	}
	printf("\n");
}

int main(void)
{
	printf("Minimal TRNG sample on %s\n", CONFIG_BOARD_TARGET);

	uint8_t rnd[16];
	int rc = sys_csrand_get(rnd, sizeof(rnd));
	if (rc == 0) {
		printf("TRNG (16 bytes): ");
		print_hex(rnd, sizeof(rnd));
	} else {
		printf("TRNG error: %d\n", rc);
	}

	return 0;
}

