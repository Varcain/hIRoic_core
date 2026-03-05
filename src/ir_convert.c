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

#include "ir_convert.h"
#include "hiroic_core.h"
#include "app_conf.h"
#include <string.h>

int is_wav_file(const char *filename)
{
	const char *ext;
	size_t len;

	if (filename == NULL) {
		return 0;
	}

	len = strlen(filename);
	if (len < 4) {
		return 0;
	}

	ext = filename + len - 4;

	return (ext[0] == '.') &&
	       (ext[1] == 'w' || ext[1] == 'W') &&
	       (ext[2] == 'a' || ext[2] == 'A') &&
	       (ext[3] == 'v' || ext[3] == 'V');
}

int ir_convert_samples(WAV_Data *wavData, int *ir,
                       unsigned int *length, unsigned int *fs)
{
	int i;
	int j;
	const unsigned char *ptr;
	unsigned char shift;

	if (wavData == NULL || ir == NULL || length == NULL || fs == NULL) {
		HIROIC_LOG("[IR] ir_convert_samples: Invalid parameters\n");
		return -1;
	}

	HIROIC_LOG("[IR] Channels=%u, Samples=%u, bps=%u, blockAlign=%u\n",
	       wavData->nChannels, wavData->n, wavData->bps,
	       wavData->blockAlign);

	if (wavData->nChannels > 1) {
		HIROIC_LOG("[IR] Unsupported number of channels %u\n",
		       wavData->nChannels);
		return -1;
	}

	if (wavData->n > IR_MAX_LEN) {
		HIROIC_LOG("[IR] Sample count %u exceeds IR_MAX_LEN %d\n",
		       wavData->n, IR_MAX_LEN);
		return -1;
	}

	if (wavData->blockAlign == 0 ||
	    wavData->blockAlign > (DSP_BITSIZE / 8)) {
		HIROIC_LOG("[IR] Invalid block align: %u\n",
		       wavData->blockAlign);
		return -1;
	}

	/* Convert samples from byte array to integer array */
	ptr = (const unsigned char *)wavData->samples;
	for (i = 0; i < (int)wavData->n; i++) {
		ir[i] = 0;
		for (j = 0; j < (int)wavData->blockAlign; j++) {
			ir[i] += (int)ptr[j + (i * (int)wavData->blockAlign)]
			         << (j * 8);
		}
	}

	/* Sign-extend sub-32-bit samples */
	if (wavData->blockAlign < 4) {
		int sign_bit = 1 << (wavData->blockAlign * 8 - 1);
		for (i = 0; i < (int)wavData->n; i++) {
			ir[i] = (ir[i] ^ sign_bit) - sign_bit;
		}
	}

	/* Convert bit size if needed */
	if (wavData->bps != DSP_BITSIZE) {
		if (DSP_BITSIZE > wavData->bps) {
			shift = DSP_BITSIZE - wavData->bps;
			for (i = 0; i < (int)wavData->n; i++) {
				ir[i] = ir[i] << shift;
			}
		} else {
			shift = wavData->bps - DSP_BITSIZE;
			for (i = 0; i < (int)wavData->n; i++) {
				ir[i] = ir[i] >> shift;
			}
		}
	}

	*length = wavData->n;
	*fs = wavData->nSamplesPerSec;

	HIROIC_LOG("[IR] Converted %u samples @ %u Hz\n",
	       wavData->n, wavData->nSamplesPerSec);
	return 0;
}
