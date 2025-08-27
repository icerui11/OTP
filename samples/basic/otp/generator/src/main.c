/* SPDX-License-Identifier: Apache-2.0 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/random/random.h>

#include <string.h>
#include <stdint.h>
#include <stdio.h>

#include <mbedtls/md.h>

#define TOTP_TIME_STEP_SECONDS 30
#define DEFAULT_DIGITS 6

#define SECRET_BYTE_LEN 20
#define BASE32_MAX_LEN ((SECRET_BYTE_LEN * 8 + 4) / 5)

static const char base32_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

static void base32_encode(const uint8_t *data, size_t data_len, char *out, size_t *out_len)
{
	uint32_t buffer = 0;
	int bits_left = 0;
	size_t out_index = 0;

	for (size_t i = 0; i < data_len; i++) {
		buffer = (buffer << 8) | data[i];
		bits_left += 8;
		while (bits_left >= 5) {
			out[out_index++] = base32_alphabet[(buffer >> (bits_left - 5)) & 0x1F];
			bits_left -= 5;
		}
	}
	if (bits_left > 0) {
		out[out_index++] = base32_alphabet[(buffer << (5 - bits_left)) & 0x1F];
	}
	out[out_index] = '\0';
	if (out_len) {
		*out_len = out_index;
	}
}

static uint64_t get_unix_time_seconds(void)
{
	uint64_t ms = k_uptime_get();
	return ms / 1000U;
}

static int compute_hmac_sha1(const uint8_t *key, size_t key_len,
                       const uint8_t *msg, size_t msg_len,
                       uint8_t *out20)
{
    const mbedtls_md_info_t *info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA1);
    if (info == NULL) {
        return -1;
    }
    int rc = mbedtls_md_hmac(info, key, key_len, msg, msg_len, out20);
    return rc == 0 ? 0 : -1;
}

static uint32_t dynamic_truncate(const uint8_t hmac[20])
{
	uint8_t offset = hmac[19] & 0x0F;
	uint32_t bin_code = ((hmac[offset] & 0x7F) << 24) |
			     (hmac[offset + 1] << 16) |
			     (hmac[offset + 2] << 8) |
			     (hmac[offset + 3]);
	return bin_code;
}

static uint32_t totp_generate(const uint8_t *secret, size_t secret_len,
			       uint64_t unix_time_seconds, uint32_t time_step,
			       uint32_t digits)
{
	uint64_t counter = unix_time_seconds / time_step;
	uint8_t msg[8];
	for (int i = 7; i >= 0; i--) {
		msg[i] = counter & 0xFF;
		counter >>= 8;
	}

	uint8_t hmac[20];
	if (compute_hmac_sha1(secret, secret_len, msg, sizeof(msg), hmac) != 0) {
		return 0;
	}

	uint32_t bin = dynamic_truncate(hmac);
	uint32_t mod = 1;
	for (uint32_t i = 0; i < digits; i++) {
		mod *= 10U;
	}
	return bin % mod;
}

void main(void)
{
	printk("OTP Generator (TOTP)\n");

	uint8_t secret[SECRET_BYTE_LEN];
	if (sys_csrand_get(secret, sizeof(secret)) != 0) {
		printk("csrand failed, falling back to pseudo-rand\n");
		for (size_t i = 0; i < sizeof(secret); i++) {
			secret[i] = (uint8_t)sys_rand8_get();
		}
	}

	char base32[BASE32_MAX_LEN + 1];
	size_t base32_len;
	base32_encode(secret, sizeof(secret), base32, &base32_len);
	printk("Secret (Base32, no padding): %s\n", base32);

	while (1) {
		uint64_t now = get_unix_time_seconds();
		uint32_t code = totp_generate(secret, sizeof(secret), now,
					 TOTP_TIME_STEP_SECONDS, DEFAULT_DIGITS);
		uint32_t rem = TOTP_TIME_STEP_SECONDS - (now % TOTP_TIME_STEP_SECONDS);
		printk("TOTP %0*u (valid %us)\n", DEFAULT_DIGITS, code, rem);
		k_sleep(K_SECONDS(1));
	}
}
