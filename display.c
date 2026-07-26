#include <stdio.h>
#include <string.h>
#include "display.h"

#define CSI     "\033["
#define RESET   CSI "0m"
#define CYAN    CSI "36m"
#define CYAN_B  CSI "1;36m"
#define WHITE_B CSI "1;37m"
#define WHITE   CSI "0;37m"
#define CYAN_D  CSI "0;36m"

void extract_category(const char *filepath, char *category, size_t cat_size)
{
	const char *last_slash = strrchr(filepath, '/');
	const char *filename = last_slash ? last_slash + 1 : filepath;
	const char *dot = strrchr(filename, '.');
	if (dot)
	{
		size_t len = dot - filename;
		if (len >= cat_size)
			len = cat_size - 1;
		memcpy(category, filename, len);
		category[len] = '\0';
	}
	else
		snprintf(category, cat_size, "%s", filename);
}

static int visible_len(const char *text)
{
	int len = 0;
	int in_escape = 0;
	for (int i = 0; text[i]; i++)
	{
		if (text[i] == '\033')
			in_escape = 1;
		else if (in_escape && text[i] == 'm')
			in_escape = 0;
		else if (!in_escape)
			len++;
	}
	return len;
}

static void print_centered(const char *text, int width)
{
	int vis = visible_len(text);
	if (vis >= width) { fputs(text, stdout); return; }
	int pad = (width - vis) / 2;
	int pad_right = width - vis - pad;
	printf(RESET);
	for (int i = 0; i < pad; i++)
		putchar(' ');
	printf("%s", text);
	for (int i = 0; i < pad_right; i++)
		putchar(' ');
}

static void print_repeated(const char *ch, int count)
{
	for (int i = 0; i < count; i++)
		fputs(ch, stdout);
}

void print_tip_box(const char *category, const char *tip)
{
	int box_width = 58;
	int inner_width = box_width - 4;

	printf("\n");

	printf(CYAN);
	printf("  \u250C");
	print_repeated("\u2500", box_width - 2);
	printf("\u2510" RESET "\n");

	printf(CYAN);
	printf("  " CYAN_B " \u2502 ");
	print_centered(CYAN_B " Linux Tip " RESET, inner_width);
	printf(" " CYAN_B "\u2502" RESET "\n");

	printf(CYAN);
	printf("  " CYAN_B " \u2502 ");
	print_repeated("\u2500", inner_width);
	printf(" " CYAN_B "\u2502" RESET "\n");

	int tip_len = strlen(tip);
	int pos = 0;

	while (pos < tip_len)
	{
		int chunk = inner_width;
		if (pos + chunk < tip_len)
		{
			int break_at = pos + chunk;
			while (break_at > pos && tip[break_at] != ' ')
				break_at--;
			if (break_at == pos)
				break_at = pos + chunk;
			else
				break_at++;
			chunk = break_at - pos;
		}
		else
		{
			chunk = tip_len - pos;
		}

		char line[256];
		int copy_len = chunk;
		if (copy_len >= (int)sizeof(line))
			copy_len = sizeof(line) - 1;
		memcpy(line, tip + pos, copy_len);
		line[copy_len] = '\0';

		int line_len = strlen(line);
		int pad_right = inner_width - line_len;

		printf(CYAN);
		printf("  " CYAN_B " \u2502 ");
		printf(WHITE "%s", line);
		for (int i = 0; i < pad_right; i++)
			putchar(' ');
		printf(" " CYAN_B "\u2502" RESET "\n");

		pos += chunk;
		while (pos < tip_len && tip[pos] == ' ')
			pos++;
	}

	printf(CYAN);
	printf("  " CYAN_B " \u2502 ");
	print_repeated("\u2500", inner_width);
	printf(" " CYAN_B "\u2502" RESET "\n");

	printf(CYAN);
	printf("  " CYAN_B " \u2502 ");
	char cat_label[128];
	snprintf(cat_label, sizeof(cat_label), CYAN_B "Category: " WHITE_B "%s", category);
	print_centered(cat_label, inner_width);
	printf(RESET " " CYAN_B "\u2502" RESET "\n");

	printf(CYAN);
	printf("  " CYAN_B "\u2514");
	print_repeated("\u2500", box_width - 2);
	printf("\u2518" RESET "\n");

	printf("\n");
}
