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

#include "hiroic_core.h"
#include <stdint.h>
#include "wav_parser.h"
#include "app_conf.h"

/* WAV file chunk identifiers */
#define CHUNK_ID_RIFF    0x46464952U  /* "RIFF" */
#define CHUNK_ID_WAVE    0x45564157U  /* "WAVE" */
#define CHUNK_ID_FMT     0x20746D66U  /* "fmt " */
#define CHUNK_ID_FACT    0x74636166U  /* "fact" */
#define CHUNK_ID_DATA    0x61746164U  /* "data" */

#define FMT_CHUNK_SIZE_MIN  16U
#define CHUNK_HEADER_SIZE   8U

static unsigned char wavBuffer[WAV_BUF_MAX_LEN]
	HIROIC_ALIGNED(4);

unsigned char *wav_parser_getWavBuff(void)
{
	return wavBuffer;
}

int wav_parser_parseWav(WAV_Data *wavData, unsigned int bytes_read)
{
	const struct wav_riff_header *riff;
	const struct wav_fmt_chunk *fmt = NULL;
	const struct wav_data_chunk *data = NULL;
	const unsigned char *samples = NULL;
	uint32_t offset;
	uint32_t end;

	if (wavData == NULL) {
		HIROIC_LOG("Invalid WAV_Data pointer\n");
		return -1;
	}

	riff = (const struct wav_riff_header *)wavBuffer;

	if (riff->chunk_id != CHUNK_ID_RIFF) {
		HIROIC_LOG("Bad RIFF chunk ID\n");
		return -1;
	}

	if (riff->format != CHUNK_ID_WAVE) {
		HIROIC_LOG("Bad WAVE ID\n");
		return -1;
	}

	end = sizeof(struct wav_riff_header) + riff->chunk_size
	      - sizeof(riff->format);
	if (end > bytes_read) {
		end = bytes_read;
	}
	offset = sizeof(struct wav_riff_header);

	while (offset + CHUNK_HEADER_SIZE <= end) {
		uint32_t ck_id = *(const uint32_t *)&wavBuffer[offset];
		uint32_t ck_size = *(const uint32_t *)&wavBuffer[offset + 4];

		if (ck_id == CHUNK_ID_FMT) {
			if (ck_size < FMT_CHUNK_SIZE_MIN) {
				HIROIC_LOG("fmt chunk too small: %u\n", (unsigned)ck_size);
				return -1;
			}
			fmt = (const struct wav_fmt_chunk *)&wavBuffer[offset];
			HIROIC_LOG("fmt chunk: format=%x ch=%u rate=%u bps=%u\n",
			       fmt->audio_format, fmt->num_channels,
			       (unsigned)fmt->sample_rate, fmt->bits_per_sample);
		} else if (ck_id == CHUNK_ID_FACT) {
			/* fact chunk is common in PCM WAVs; skip it */
		} else if (ck_id == CHUNK_ID_DATA) {
			data = (const struct wav_data_chunk *)&wavBuffer[offset];
			samples = &wavBuffer[offset + CHUNK_HEADER_SIZE];
			HIROIC_LOG("data chunk: %u bytes\n", (unsigned)data->chunk_size);
			break;
		} else {
			HIROIC_LOG("skipping unknown chunk 0x%08x (%u bytes)\n",
			       (unsigned)ck_id, (unsigned)ck_size);
		}

		offset += CHUNK_HEADER_SIZE + ck_size;
	}

	if (fmt == NULL) {
		HIROIC_LOG("Missing fmt chunk\n");
		return -1;
	}

	if (fmt->audio_format != WAVE_FORMAT_PCM) {
		HIROIC_LOG("Unsupported audio format: 0x%x\n", fmt->audio_format);
		return -1;
	}

	if (fmt->bits_per_sample != 16 && fmt->bits_per_sample != 24
	    && fmt->bits_per_sample != 32) {
		HIROIC_LOG("Unsupported bits per sample: %u\n", fmt->bits_per_sample);
		return -1;
	}

	if (fmt->num_channels < 1) {
		HIROIC_LOG("Invalid channel count: %u\n", fmt->num_channels);
		return -1;
	}

	if (fmt->sample_rate == 0) {
		HIROIC_LOG("Invalid sample rate\n");
		return -1;
	}

	uint16_t expected_block_align = fmt->num_channels
					* (fmt->bits_per_sample / 8);
	if (fmt->block_align != expected_block_align) {
		HIROIC_LOG("block_align mismatch: got %u, expected %u\n",
		       fmt->block_align, expected_block_align);
		return -1;
	}

	uint32_t expected_byte_rate = fmt->sample_rate * fmt->block_align;
	if (fmt->byte_rate != expected_byte_rate) {
		HIROIC_LOG("byte_rate mismatch: got %u, expected %u\n",
		       (unsigned)fmt->byte_rate, (unsigned)expected_byte_rate);
		return -1;
	}

	if (data == NULL || samples == NULL || data->chunk_size == 0) {
		HIROIC_LOG("No sample data found\n");
		return -1;
	}

	uint32_t dataCkSize = data->chunk_size;
	uint32_t numSamples = dataCkSize / fmt->block_align;

	if (numSamples > IR_MAX_LEN) {
		HIROIC_LOG("WAV truncated from %u to %u samples\n",
		       (unsigned)numSamples, IR_MAX_LEN);
		numSamples = IR_MAX_LEN;
	}

	wavData->formatCode = (Format_Code)fmt->audio_format;
	wavData->nChannels = fmt->num_channels;
	wavData->nSamplesPerSec = fmt->sample_rate;
	wavData->blockAlign = fmt->block_align;
	wavData->bps = fmt->bits_per_sample;
	wavData->n = numSamples;
	wavData->samples = (void *)samples;

	HIROIC_LOG("Done parsing!\n");
	return 0;
}
