/**
 * @file id3_reader.c
 * @brief Implementation of functions for reading ID3 tags from MP3 files.
 */
/**/

#include <stdio.h>
#include <stdlib.h>
#include "id3_reader.h"
#include "error_handling.h"
#include "id3_utils.h"
#include <string.h>


/**
TODO: Add documention as sample given
 */
TagData* read_id3_tags(const char *filename)
{
	FILE *fp;
	unsigned char header[10];
	fp = fopen(filename, "rb");

	if (fp == NULL)
	{
		perror("fopen");
		return NULL;
	}

	if (!check_id3_tag_presence(filename))
	{
		fclose(fp);
		display_error("ID3 tag not found.");
		return NULL;
	}
	if (fread(header, 1, 10, fp) != 10)
	{
		fclose(fp);
		display_error("Failed to read ID3 header.");
		return NULL;
	}
	TagData *data = create_tag_data();

	if (data == NULL)
	{
		fclose(fp);
		display_error("Memory allocation failed.");
		return NULL;
	}

	if (header[3] != 3 && header[3] != 4)
	{
		fclose(fp);
		free_tag_data(data);
		display_error("Unsupported ID3 version.");
		return NULL;
	}
	unsigned int tag_size;
	unsigned int bytes_read = 0;
	unsigned char frame_header[10];

	tag_size = ((header[6] & 0x7F) << 21) |
		((header[7] & 0x7F) << 14) |
		((header[8] & 0x7F) << 7)  |
		(header[9] & 0x7F);

	while (bytes_read < tag_size)
	{     
		unsigned int frame_size;
		char *frame_data;

		if (fread(frame_header, 1, 10, fp) != 10)
		{
			break;
		}

		bytes_read += 10;
		frame_size = ((frame_header[4] & 0x7F )<< 21) |
			((frame_header[5] & 0x7F) << 14) |
			((frame_header[6] & 0x7F) << 7)  |
			(frame_header[7] & 0x7F);

		frame_data = malloc(frame_size + 1);

		if (frame_data == NULL)
		{
			free_tag_data(data);
			fclose(fp);
			display_error("Memory allocation failed.");
			return NULL;
		}

		if (fread(frame_data, 1, frame_size, fp) != frame_size)
		{
			free(frame_data);
			free_tag_data(data);
			fclose(fp);
			display_error("Failed to read frame data.");
			return NULL;
		}

		frame_data[frame_size] = '\0';

		if (strncmp((char *)frame_header, "TIT2", 4) == 0)
		{
			data->title = strdup(frame_data + 1);
		}
		else if (strncmp((char *)frame_header, "TPE1", 4) == 0)
		{
			data->artist = strdup(frame_data + 1);
		}
		else if (strncmp((char *)frame_header, "TALB", 4) == 0)
		{
			data->album = strdup(frame_data + 1);
		}
		else if (strncmp((char *)frame_header, "TYER", 4) == 0)
		{
			data->year = strdup(frame_data + 1);
		}
		else if (strncmp((char *)frame_header, "COMM", 4) == 0)
		{  
			data->comment = strdup(frame_data + 8); 
		}

		else if (strncmp((char *)frame_header, "TCON", 4) == 0)
		{
			data->genre = strdup(frame_data + 1);
		}
		else if (strncmp((char *)frame_header, "TCOM", 4) == 0)
		{
			data->composer = strdup(frame_data + 1);
		}


		free(frame_data);

		bytes_read += frame_size;


	}
	data->version = malloc(4);

	if (data->version == NULL)
	{
		fclose(fp);
		free_tag_data(data);
		display_error("Memory allocation failed.");
		return NULL;
	}

	sprintf(data->version, "2.%d", header[3]);

	fclose(fp);

	return data;
}


/**
TODO: Add documention as sample given
 */
void display_metadata(const TagData *data)
{
	printf("--------------------------------\n");
	printf("       MP3 TAG INFORMATION\n");
	printf("--------------------------------\n");

	printf("Version : %s\n", data->version ? data->version : "Not available");
	printf("Title   : %s\n", data->title ? data->title : "Not available");
	printf("Artist  : %s\n", data->artist ? data->artist : "Not available");
	printf("Album   : %s\n", data->album ? data->album : "Not available");
	printf("Year    : %s\n", data->year ? data->year : "Not available");
	printf("Comment : %s\n", data->comment ? data->comment : "Not available");
	printf("Genre   : %s\n", data->genre ? data->genre : "Not available");
	printf("Composer: %s\n", data->composer ? data->composer : "Not available");
	printf("--------------------------------\n");
}

/**
TODO: Add documention as sample given
 */
void view_tags(const char *filename) {
	TagData *data = read_id3_tags(filename);
	if (!data) {
		display_error("Failed to read ID3 tags.");
		return;
	}
	display_metadata(data);
	free_tag_data(data);
}

