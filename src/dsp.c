/*
 * Copyright (C) 2026 Kamil Lulko <kamil.lulko@gmail.com>
 *
 * This file is part of hIRoic.
 *
 * hIRoic is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * hIRoic is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with hIRoic. If not, see <https://www.gnu.org/licenses/>.
 */

#include "dsp.h"
#include "arm_math.h"
#include "arm_const_structs.h"
#include "app_conf.h"
#include <stdint.h>
#include "hiroic_core.h"
#include <string.h>

/* Calculate maximum FFT size needed: next power of 2 >= (DSP_BUFFER_SIZE + COEF_MAX - 1) */
#define NEXT_POWER_OF_2(n) \
	((n) <= 16 ? 16 : \
	 (n) <= 32 ? 32 : \
	 (n) <= 64 ? 64 : \
	 (n) <= 128 ? 128 : \
	 (n) <= 256 ? 256 : \
	 (n) <= 512 ? 512 : \
	 (n) <= 1024 ? 1024 : \
	 (n) <= 2048 ? 2048 : \
	 (n) <= 4096 ? 4096 : 8192)

#define FFT_SIZE_MAX NEXT_POWER_OF_2(DSP_BUFFER_SIZE + COEF_MAX - 1)

static const q31_t coef[460] = {
1661309, 4930648, 7210357, 7969177, 7723002, 5464464, 1984651, -794875,
-2796633, -3648160, -2653684, -836352, 464958, 1365160, 1972757, 1848331,
1180310, 731415, 717919, 922550, 1275760, 1582588, 1453341, 1049706,
603812, 209076, 107894, 214546, 481429, 761787, 712907, 274775,
59021, 104408, -34271, -191000, 2029, 330768, 529940, 744128,
939604, 984893, 819031, 480627, 155519, 58231, -11306, -169842,
-225034, -269277, -327872, -277797, -167466, 6559, 216122, 344417,
401998, 392012, 287314, 120829, 32078, -42779, -147295, -219221,
-331460, -517333, -633749, -585849, -381404, -107821, 112302, 173400,
140034, 73189, -98481, -327596, -533992, -682236, -691383, -586081,
-377214, -135576, 11395, 35484, -27636, -94583, -156194, -260365,
-372756, -506796, -729598, -1014327, -1227488, -1324328, -1308442, -1147178,
-898656, -675775, -434568, -186190, -34530, -12042, -62766, -169751,
-247655, -224762, -154416, -86099, -34684, -90304, -291921, -577258,
-854364, -1042891, -1125208, -1102981, -960011, -697752, -373692, -68320,
129467, 147499, 38310, -135702, -336464, -508343, -613859, -656458,
-632766, -590802, -554812, -539828, -535479, -552653, -575539, -551254,
-479208, -388482, -280932, -188891, -148600, -187472, -282625, -403278,
-506668, -556003, -574908, -596398, -606886, -621437, -657285, -683028,
-676190, -669889, -663549, -635631, -592443, -551325, -517988, -519606,
-555615, -596282, -626946, -662941, -682516, -685371, -686464, -672695,
-626150, -584311, -557855, -526945, -479535, -425720, -372816, -341146,
-330796, -335401, -337198, -344065, -339651, -309170, -264948, -212230,
-153116, -114407, -105583, -126220, -164109, -205744, -244452, -276518,
-286997, -283497, -277057, -291742, -335523, -397582, -442113, -447574,
-410165, -354889, -298079, -251432, -213423, -184756, -163122, -148486,
-133147, -129174, -133040, -138719, -151226, -175940, -193406, -195089,
-174635, -140435, -106748, -85264, -78475, -84803, -88275, -92405,
-106339, -131515, -152085, -162595, -158666, -144259, -121234, -99659,
-75353, -56763, -60452, -96771, -142862, -183279, -202670, -199021,
-183345, -164038, -139892, -121563, -103946, -84017, -64141, -47798,
-20249, 25239, 83609, 134201, 165847, 169888, 165044, 164379,
164671, 158121, 154150, 158238, 182871, 229292, 280488, 305316,
300563, 284789, 277340, 272924, 261241, 228559, 183737, 142701,
123369, 129259, 157078, 188428, 218321, 250473, 284389, 309007,
315436, 296496, 269260, 247927, 240640, 235263, 221857, 200672,
182100, 167269, 165164, 172153, 174442, 165984, 164527, 175148,
196368, 219246, 244733, 263761, 265484, 244305, 211447, 177163,
158047, 154144, 161598, 173965, 190889, 212654, 243821, 273860,
302251, 330552, 354080, 360813, 347935, 312144, 270099, 235188,
226173, 257372, 312481, 348572, 346610, 313908, 279990, 261089,
253705, 250530, 253648, 256113, 260114, 261465, 262653, 266349,
278073, 301732, 342623, 391215, 434624, 448272, 431477, 400675,
379375, 374685, 383163, 392672, 398699, 393113, 376135, 347456,
314434, 282313, 262187, 252215, 250340, 256549, 271266, 284861,
292427, 300183, 321547, 343605, 349700, 332540, 296851, 248744,
199731, 159437, 139757, 137221, 143568, 149163, 161016, 184377,
214094, 231485, 235729, 234797, 239760, 248530, 261567, 278008,
300532, 320650, 340412, 358180, 365448, 351189, 324367, 300180,
294239, 307454, 329377, 337892, 325254, 298077, 271287, 246776,
226206, 210965, 204223, 205353, 222389, 246375, 265331, 271910,
269346, 262684, 261642, 265233, 268404, 263395, 249472, 221831,
193124, 175676, 171894, 175409, 181147, 187081, 196383, 204761,
214513, 223996, 230166, 230470, 231660, 236498, 249634, 263781,
272982, 271766, 259570, 231948, 191941, 148674, 118520, 105736,
107432, 114281, 125499, 142958, 160892, 165746, 162931, 162017,
169763, 181232, 197076, 214944, 225715, 223426, 219779, 219325,
218365, 209609, 192655, 161471
};

/* Frequency-domain convolution buffers */
static q31_t ir_fft[FFT_SIZE_MAX * 2];
static q31_t input_fft[FFT_SIZE_MAX * 2];
static q31_t output_fft[FFT_SIZE_MAX * 2];
static q31_t overlap_buffer[FFT_SIZE_MAX];
static q31_t work_buffer[FFT_SIZE_MAX];

static unsigned int fft_size = 0;
static unsigned int fft_log2n = 0;
static unsigned int overlap_size = 0;
static const arm_cfft_instance_q31 *fft_instance = NULL;
static unsigned int ir_boost_bits = 0;

/*
 * Gain compensation for CMSIS-DSP Q31 fixed-point pipeline.
 *
 * Each arm_cfft_q31 (forward or inverse) scales output by 1/N, losing
 * log2(N) bits.  arm_cmplx_mult_cmplx_q31 outputs 3.29 format (>>33),
 * losing 2 additional bits vs Q31.
 *
 * Total bits to recover: 2 * log2(N) + 2 - ir_boost_bits.
 * ir_boost_bits is the left-shift applied to IR FFT bins at load time
 * to maximize Q31 utilization and reduce IFFT rounding noise.
 *
 * All gain recovery is applied at the Q31-to-int16 output conversion
 * where clamping prevents overflow.  No intermediate shifts are used,
 * because even small left-shifts in the frequency domain can overflow
 * Q31 on bins with concentrated energy.
 */

static unsigned int calculate_next_power_of_2(unsigned int n)
{
	unsigned int power = 1;
	unsigned int max_power = 4096;

	while (power < n && power < max_power) {
		power <<= 1;
	}

	if (n > max_power) {
		return max_power;
	}

	return power;
}

static const arm_cfft_instance_q31 *get_fft_instance(unsigned int size)
{
	switch (size) {
		case 16:   return &arm_cfft_sR_q31_len16;
		case 32:   return &arm_cfft_sR_q31_len32;
		case 64:   return &arm_cfft_sR_q31_len64;
		case 128:  return &arm_cfft_sR_q31_len128;
		case 256:  return &arm_cfft_sR_q31_len256;
		case 512:  return &arm_cfft_sR_q31_len512;
		case 1024: return &arm_cfft_sR_q31_len1024;
		case 2048: return &arm_cfft_sR_q31_len2048;
		case 4096: return &arm_cfft_sR_q31_len4096;
		default:
			HIROIC_LOG("Error: Unsupported FFT size %u\n", size);
			return NULL;
	}
}

static void set_fft_size(unsigned int ir_len)
{
	unsigned int min_fft_size = DSP_BUFFER_SIZE + ir_len - 1;
	unsigned int max_supported_fft = 4096;

	if (min_fft_size > max_supported_fft) {
		HIROIC_LOG("Error: Required FFT size %u exceeds maximum %u\n",
		       min_fft_size, max_supported_fft);
		fft_size = 0;
		overlap_size = 0;
		fft_instance = NULL;
		return;
	}

	fft_size = calculate_next_power_of_2(min_fft_size);
	overlap_size = fft_size - DSP_BUFFER_SIZE;
	fft_instance = get_fft_instance(fft_size);

	/* Compute log2(fft_size) for gain compensation shifts */
	{
		unsigned int tmp = fft_size;
		fft_log2n = 0;
		while (tmp > 1) {
			tmp >>= 1;
			fft_log2n++;
		}
	}

	if (fft_instance == NULL) {
		HIROIC_LOG("Error: Cannot find FFT instance for size %u\n", fft_size);
		fft_size = 0;
		fft_log2n = 0;
		overlap_size = 0;
	}
}

void dsp_init(void)
{
	memset(overlap_buffer, 0, sizeof(overlap_buffer));

	dsp_loadIR((const int *)coef, sizeof(coef) / sizeof(coef[0]), 44100);
}

static void dsp_process_freq_domain(int16_t *out, int16_t *in)
{
	unsigned int i;

	if (fft_instance == NULL || fft_size == 0) {
		memcpy(out, in, DSP_BUFFER_SIZE * sizeof(int16_t));
		return;
	}

	/* Convert 16-bit input to Q31 complex format (interleaved real/imag) */
	for (i = 0; i < DSP_BUFFER_SIZE; i++) {
		input_fft[i * 2] = (q31_t)in[i] << 16;
		input_fft[i * 2 + 1] = 0;
	}

	/* Zero-pad remaining complex pairs to fft_size */
	memset(&input_fft[DSP_BUFFER_SIZE * 2], 0,
	       (fft_size - DSP_BUFFER_SIZE) * 2 * sizeof(q31_t));

	/* FFT */
	arm_cfft_q31(fft_instance, input_fft, 0, 1);

	/* Complex multiply with IR frequency response */
	arm_cmplx_mult_cmplx_q31(input_fft, ir_fft, output_fft, fft_size);

	/* IFFT */
	arm_cfft_q31(fft_instance, output_fft, 1, 1);

	/* Extract real part from complex output */
	for (i = 0; i < fft_size; i++) {
		work_buffer[i] = output_fft[i * 2];
	}

	/* Overlap-add */
	arm_add_q31(work_buffer, overlap_buffer, work_buffer, overlap_size);

	/* Save overlap for next block */
	for (i = 0; i < overlap_size; i++) {
		overlap_buffer[i] = work_buffer[DSP_BUFFER_SIZE + i];
	}

	/* Convert Q31 to int16 with all gain compensation applied here.
	 * Normal Q31->int16 is >>16; left-shift by gain_bits recovers
	 * the 2*log2(N)+2 bits lost by the two FFT passes and >>33 multiply.
	 * Use int64_t to avoid overflow before clamping. */
	{
		unsigned int gain_bits = 2 * fft_log2n + 2 - ir_boost_bits;
		for (i = 0; i < DSP_BUFFER_SIZE; i++) {
			int64_t val;
			if (gain_bits <= 16) {
				val = (int64_t)work_buffer[i] >> (16 - gain_bits);
			} else {
				val = (int64_t)work_buffer[i] << (gain_bits - 16);
			}
			if (val > 32767) {
				out[i] = 32767;
			} else if (val < -32768) {
				out[i] = -32768;
			} else {
				out[i] = (int16_t)val;
			}
		}
	}
}

void dsp_process(int16_t *out, int16_t *in)
{
	dsp_process_freq_domain(out, in);
}

void dsp_loadIR(const int *ir, unsigned int length, unsigned int fs)
{
	unsigned int i;
	unsigned int actualLength = length;

	if (ir == NULL || length == 0) {
		return;
	}

	if (length > COEF_MAX) {
		HIROIC_LOG("IR length %u exceeds maximum %u\n", length, COEF_MAX);
		actualLength = COEF_MAX;
	}

	if (fs != DSP_RATE) {
		HIROIC_LOG("Warning: IR sample rate %u != DSP rate %u (resampling not implemented)\n",
		       fs, DSP_RATE);
	}

	set_fft_size(actualLength);

	if (fft_instance == NULL) {
		HIROIC_LOG("Error: Failed to initialize FFT for IR length %u\n", actualLength);
		return;
	}

	/* Copy IR to padded buffer */
	for (i = 0; i < actualLength; i++) {
		work_buffer[i] = (q31_t)ir[i];
	}

	/* Normalize IR: scale peak to -15 dB below Q31_MAX
	 * 0x16A09E66 ≈ 0x20000000 / sqrt(2), i.e. -9 dB below old target */
	{
		q31_t peak = 0;
		for (i = 0; i < actualLength; i++) {
			q31_t v = work_buffer[i] < 0 ? -work_buffer[i] : work_buffer[i];
			if (v > peak) peak = v;
		}
		if (peak > 0) {
			for (i = 0; i < actualLength; i++) {
				work_buffer[i] = (q31_t)(((int64_t)work_buffer[i] * 0x16A09E66LL) / peak);
			}
		}
	}

	/* Zero-pad */
	memset(&work_buffer[actualLength], 0,
	       (fft_size - actualLength) * sizeof(q31_t));

	/* Convert real IR to complex format */
	for (i = 0; i < fft_size; i++) {
		ir_fft[i * 2] = work_buffer[i];
		ir_fft[i * 2 + 1] = 0;
	}

	/* FFT of IR */
	arm_cfft_q31(fft_instance, ir_fft, 0, 1);

	/* Remove DC from IR frequency response (cabs don't reproduce DC) */
	ir_fft[0] = 0;
	ir_fft[1] = 0;

	/* Boost IR frequency bins to maximize Q31 utilization.
	 * Reduces IFFT rounding noise by operating on larger values.
	 * Zero runtime cost — computed once at IR load. */
	{
		q31_t peak_bin = 0;
		for (i = 0; i < fft_size * 2; i++) {
			q31_t v = ir_fft[i] < 0 ? -ir_fft[i] : ir_fft[i];
			if (v > peak_bin) peak_bin = v;
		}
		ir_boost_bits = 0;
		if (peak_bin > 0) {
			q31_t shifted = peak_bin;
			while (shifted <= (q31_t)0x3FFFFFFF && ir_boost_bits < 2 * fft_log2n + 2) {
				shifted <<= 1;
				ir_boost_bits++;
			}
		}
		if (ir_boost_bits > 0) {
			for (i = 0; i < fft_size * 2; i++) {
				ir_fft[i] <<= ir_boost_bits;
			}
		}
	}

	/* Clear overlap buffer */
	memset(overlap_buffer, 0, overlap_size * sizeof(q31_t));

	HIROIC_LOG("IR loaded: %u samples, FFT %u, boost %u bits, gain_bits %u\n",
	       actualLength, fft_size, ir_boost_bits, 2 * fft_log2n + 2 - ir_boost_bits);
}
