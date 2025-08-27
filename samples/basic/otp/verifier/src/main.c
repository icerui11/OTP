/* SPDX-License-Identifier: Apache-2.0 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <ctype.h>

#include <tinycrypt/hmac.h>
#include <tinycrypt/sha1.h>

#define TOTP_TIME_STEP_SECONDS 30
#define DEFAULT_DIGITS 6

/* Configure the Base32 secret here (no padding). Example placeholder below. */
#ifndef OTP_BASE32_SECRET
#define OTP_BASE32_SECRET "JBSWY3DPEHPK3PXP" /* "Hello!\xDE\xAD\xBE\xEF" example */
#endif

static int base32_value(char c)
{
	if (c >= 'A' && c <= 'Z') {
		return c - 'A';
	}
	if (c >= '2' && c <= '7') {
		return 26 + (c - '2');
	}
	return -1;
}

static size_t base32_decode(const char *in, uint8_t *out, size_t out_max)
{
	uint32_t buffer = 0;
	int bits_left = 0;
	size_t out_index = 0;

	for (size_t i = 0; in[i] != '\0'; i++) {
		char c = toupper((unsigned char)in[i]);
		if (c == '=') {
			break;
		}
		int v = base32_value(c);
		if (v < 0) {
			continue; /* skip non-base32 characters (spaces, newlines) */
		}
		buffer = (buffer << 5) | (uint32_t)v;
		bits_left += 5;
		if (bits_left >= 8) {
			bits_left -= 8;
			if (out_index < out_max) {
				out[out_index++] = (uint8_t)((buffer >> bits_left) & 0xFF);
			}
		}
	}
	return out_index;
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
	struct tc_hmac_state_struct h;
	int rc;

	rc = tc_hmac_set_key(&h, key, key_len);
	if (rc != TC_CRYPTO_SUCCESS) {
		return -1;
	}
	tc_hmac_init(&h);
	tc_hmac_update(&h, msg, msg_len);
	tc_hmac_final(out20, TC_SHA1_DIGEST_SIZE, &h);
	return 0;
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

static bool totp_verify_window(const uint8_t *secret, size_t secret_len,
				 uint64_t now_seconds, uint32_t time_step,
				 uint32_t digits, uint32_t code,
				 int window)
{
	for (int w = -window; w <= window; w++) {
		uint64_t t = (uint64_t)((int64_t)now_seconds + (int64_t)w * (int64_t)time_step);
		uint32_t expect = totp_generate(secret, secret_len, t, time_step, digits);
		if (expect == code) {
			return true;
		}
	}
	return false;
}

void main(void)
{
	printk("OTP Verifier (TOTP)\n");
	printk("Base32 Secret: %s\n", OTP_BASE32_SECRET);

	uint8_t secret[64];
	size_t secret_len = base32_decode(OTP_BASE32_SECRET, secret, sizeof(secret));
	if (secret_len == 0) {
		printk("Failed to decode base32 secret\n");
		return;
	}

	while (1) {
		uint64_t now = get_unix_time_seconds();
		uint32_t code = totp_generate(secret, secret_len, now,
					 TOTP_TIME_STEP_SECONDS, DEFAULT_DIGITS);
		bool ok = totp_verify_window(secret, secret_len, now,
					     TOTP_TIME_STEP_SECONDS, DEFAULT_DIGITS,
					     code, 1);
		uint32_t rem = TOTP_TIME_STEP_SECONDS - (now % TOTP_TIME_STEP_SECONDS);
		printk("Code %0*u -> %s (valid %us)\n", DEFAULT_DIGITS, code,
		       ok ? "ACCEPT" : "REJECT", rem);
		k_sleep(K_SECONDS(1));
	}
}
