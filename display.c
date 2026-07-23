#include <stdio.h>
#include <string.h>
#include "display.h"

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
	int pad = (width - vis) / 2;
	int pad_right = width - vis - pad;
	printf("\033[0m");
	for (int i = 0; i < pad; i++)
		putchar(' ');
	printf("%s", text);
	for (int i = 0; i < pad_right; i++)
		putchar(' ');
}

static void print_repeated(const char *ch, int count)
{
	for (int i = 0; i < count; i++)
		printf("%s", ch);
}

void print_tip_box(const char *category, const char *tip)
{
	int box_width = 58;
	int inner_width = box_width - 4;

	printf("\n");

	printf("\033[36m");
	printf("  \u250C");
	print_repeated("\u2500", box_width - 2);
	printf("\u2510\033[0m\n");

	printf("\033[36m");
	printf("  \033[1;36m \u2502 ");
	print_centered("\033[1;37m\033[1;36m\033[1m Linux Tip \033[0m", inner_width);
	printf(" \033[1;36m\u2502\033[0m\n");

	printf("\033[36m");
	printf("  \033[1;36m \u2502 ");
	print_repeated("\u2500", inner_width);
	printf(" \033[1;36m\u2502\033[0m\n");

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

		printf("\033[36m");
		printf("  \033[1;36m \u2502 ");
		printf("\033[0;37m%s", line);
		for (int i = 0; i < pad_right; i++)
			putchar(' ');
		printf(" \033[1;36m\u2502\033[0m\n");

		pos += chunk;
		while (pos < tip_len && tip[pos] == ' ')
			pos++;
	}

	printf("\033[36m");
	printf("  \033[1;36m \u2502 ");
	print_repeated("\u2500", inner_width);
	printf(" \033[1;36m\u2502\033[0m\n");

	printf("\033[36m");
	printf("  \033[1;36m \u2502 ");
	char cat_label[128];
	snprintf(cat_label, sizeof(cat_label), "\033[0;36m\033[1mCategory: \033[1;37m%s", category);
	print_centered(cat_label, inner_width);
	printf("\033[0m \033[1;36m\u2502\033[0m\n");

	printf("\033[36m");
	printf("  \033[1;36m\u2514");
	print_repeated("\u2500", box_width - 2);
	printf("\u2518\033[0m\n");

	printf("\n");
}
