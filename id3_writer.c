/**
 * @file id3_writer.c
 * @brief Implementation of functions for writing and editing ID3 tags in MP3 files.
 */

#include <stdio.h>
#include <string.h>
#include "id3_writer.h"
#include "id3_reader.h"
#include "id3_utils.h"
#include <stdlib.h>

static void write_uint32(unsigned char *buffer, unsigned int value)
{
	buffer[0] = (value >> 24) & 0xFF;
	buffer[1] = (value >> 16) & 0xFF;
	buffer[2] = (value >> 8) & 0xFF;
	buffer[3] = value & 0xFF;
}
static int write_text_frame(FILE *fp, const char *frame_id, const char *text)
{
	unsigned char header[10];
	unsigned int size;

	if (text == NULL)
	{
		return 0;
	}

	size = strlen(text) + 1;

	memcpy(header, frame_id, 4);
	write_uint32(header + 4, size);

	header[8] = 0;
	header[9] = 0;

	if (fwrite(header, 1, 10, fp) != 10)
	{
		return 1;
	}

	if (fputc(0, fp) == EOF)
	{
		return 1;
	}

	if (fwrite(text, 1, strlen(text), fp) != strlen(text))
	{
		return 1;
	}

	return 0;
}
static int write_comment_frame(FILE *fp, const char *text)
{
        unsigned char header[10];
        unsigned int size;

        if (text == NULL)
        {
                return 0;
        }

        /*
         * COMM frame:
         * 1 byte  : text encoding
         * 3 bytes : language
         * 4 bytes : description
         * text    : comment
         */

        size = 1 + 3 + 4 + strlen(text);

        memcpy(header, "COMM", 4);

        header[4] = (size >> 24) & 0xFF;
        header[5] = (size >> 16) & 0xFF;
        header[6] = (size >> 8) & 0xFF;
        header[7] = size & 0xFF;

        header[8] = 0;
        header[9] = 0;

        if (fwrite(header, 1, 10, fp) != 10)
        {
                return 1;
        }

        /* ISO-8859-1 encoding */
        if (fputc(0, fp) == EOF)
        {
                return 1;
        }

        /* Language: eng */
        if (fwrite("eng", 1, 3, fp) != 3)
        {
                return 1;
        }

        /* Empty description */
        if (fwrite("\0\0\0\0", 1, 4, fp) != 4)
        {
                return 1;
        }

        if (fwrite(text, 1, strlen(text), fp) != strlen(text))
        {
                return 1;
        }

        return 0;
}/**
 * @brief Writes the ID3 tags to an MP3 file.
 * 
 * @param filename The name of the MP3 file.
 * @param data Pointer to the TagData structure containing the ID3 tags.
 * @return 0 on success, non-zero on failure.
 */
/** TODO: Add documentation as sample given above */

int write_id3_tags(const char *filename, const TagData *data)
{
        FILE *src;
        FILE *tmp;
        unsigned char header[10];
        unsigned int old_tag_size;
        unsigned int new_tag_size = 0;
        char temp_filename[512];

        if (data == NULL)
        {
                return 1;
        }

        src = fopen(filename, "rb");

        if (src == NULL)
        {
                perror("fopen");
                return 1;
        }

        if (fread(header, 1, 10, src) != 10)
        {
                fclose(src);
                return 1;
        }

        if (header[0] != 'I' ||
            header[1] != 'D' ||
            header[2] != '3')
        {
                fclose(src);
                return 1;
        }

        old_tag_size = ((header[6] & 0x7F) << 21) |
                       ((header[7] & 0x7F) << 14) |
                       ((header[8] & 0x7F) << 7) |
                       (header[9] & 0x7F);

        /*
         * Calculate the size of all new frames.
         */
        if (data->title)
                new_tag_size += 10 + 1 + strlen(data->title);

        if (data->artist)
                new_tag_size += 10 + 1 + strlen(data->artist);

        if (data->album)
                new_tag_size += 10 + 1 + strlen(data->album);

        if (data->year)
                new_tag_size += 10 + 1 + strlen(data->year);

        if (data->comment)
                new_tag_size += 10 + 1 + 3 + 4 + strlen(data->comment);

        if (data->genre)
                new_tag_size += 10 + 1 + strlen(data->genre);

        if (data->composer)
                new_tag_size += 10 + 1 + strlen(data->composer);

        /*
         * Create a temporary file.
         */
        snprintf(temp_filename, sizeof(temp_filename),
                 "%s.tmp", filename);

        tmp = fopen(temp_filename, "wb");

        if (tmp == NULL)
        {
                fclose(src);
                perror("fopen");
                return 1;
        }

        /*
         * Update the ID3 tag size in the header.
         */
        header[6] = (new_tag_size >> 21) & 0x7F;
        header[7] = (new_tag_size >> 14) & 0x7F;
        header[8] = (new_tag_size >> 7) & 0x7F;
        header[9] = new_tag_size & 0x7F;

        /*
         * Write the new ID3 header.
         */
        if (fwrite(header, 1, 10, tmp) != 10)
        {
                fclose(src);
                fclose(tmp);
                remove(temp_filename);
                return 1;
        }

        /*
         * Write all ID3 frames.
         */
        if (write_text_frame(tmp, "TIT2", data->title) != 0 ||
            write_text_frame(tmp, "TPE1", data->artist) != 0 ||
            write_text_frame(tmp, "TALB", data->album) != 0 ||
            write_text_frame(tmp, "TYER", data->year) != 0 ||
            write_comment_frame(tmp, data->comment) != 0 ||
            write_text_frame(tmp, "TCON", data->genre) != 0 ||
            write_text_frame(tmp, "TCOM", data->composer) != 0)
        {
                fclose(src);
                fclose(tmp);
                remove(temp_filename);
                return 1;
        }

        /*
         * Move to the beginning of the MP3 audio data
         * in the original file.
         */
        if (fseek(src, 10 + old_tag_size, SEEK_SET) != 0)
        {
                fclose(src);
                fclose(tmp);
                remove(temp_filename);
                return 1;
        }

        /*
         * Copy the original MP3 audio data.
         */
        {
                unsigned char buffer[4096];
                size_t bytes;

                while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0)
                {
                        if (fwrite(buffer, 1, bytes, tmp) != bytes)
                        {
                                fclose(src);
                                fclose(tmp);
                                remove(temp_filename);
                                return 1;
                        }
                }
        }

        fclose(src);
        fclose(tmp);

        /*
         * Replace the original file with the rebuilt file.
         */
        if (remove(filename) != 0)
        {
                remove(temp_filename);
                return 1;
        }

        if (rename(temp_filename, filename) != 0)
        {
                remove(temp_filename);
                return 1;
        }

        return 0;
}

int edit_tag(const char *filename, const char *tag, const char *value) {

	TagData *data = read_id3_tags(filename);

	if (data == NULL)
	{
		return 1;
	}

	if (strcmp(tag, "-t") == 0)
	{
		free(data->title);
		data->title = strdup(value);
	}
	else if (strcmp(tag, "-T") == 0)
	{
		free(data->artist);
		data->artist = strdup(value);
	}
	else if (strcmp(tag, "-a") == 0)
	{
		free(data->album);
		data->album = strdup(value);
	}
	else if (strcmp(tag, "-A") == 0)
	{
		free(data->year);
		data->year = strdup(value);
	}
	else if (strcmp(tag, "-y") == 0)
	{
		free(data->comment);
		data->comment = strdup(value);
	}
	else if (strcmp(tag, "-c") == 0)
	{
		free(data->genre);
		data->genre = strdup(value);
	}
	else if (strcmp(tag, "-g") == 0)
	{
		free(data->composer);
		data->composer = strdup(value);
	}
	else
	{
		free_tag_data(data);
		return 1;
	}

	if (write_id3_tags(filename, data) != 0)
	{
		free_tag_data(data);
		return 1;
	}

	free_tag_data(data);

	return 0;
}



