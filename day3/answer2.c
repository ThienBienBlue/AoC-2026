#include <stdio.h>
#include <stdlib.h>

typedef struct array_char array_char;
struct array_char
{
	int i;
	int capacity;
	char* buffer;
};

array_char input()
{
	array_char input = {
		.i = 0,
		.capacity = 16,
		.buffer = calloc(16, sizeof(char)),
	};

	for (char c; EOF != (c = getchar());)
	{
		if (!(input.i < input.capacity))
		{
			int expanded_capacity = 2 * input.capacity;
			char* expanded_buffer = realloc(input.buffer, sizeof(char) * expanded_capacity);

			input.capacity = expanded_capacity;
			input.buffer = expanded_buffer;
		}
		input.buffer[input.i] = c;
		input.i++;
	}

	return input;
}

char read_grid(array_char const grid, int rows, int cols, int r, int c)
{
	if (r < rows && c < cols)
	{
		int i = r * (rows + 1) + c;

		return grid.buffer[i];
	}
	else
	{
		return 0;
	}
}

int main()
{
	array_char grid = input();
	int rows = 0;
	int cols = 0;

	char const* buffer = grid.buffer;
	char c_prior = 0;

	for (int i = 0; i < grid.i; i++)
	{
		char c = buffer[i];

		if ('\n' == c_prior && '\n' == c)
		{
			continue;
		}

		if (0 == rows && '\n' != c)
		{
			cols++;
		}
		if ('\n' == c)
		{
			rows++;
		}

		c_prior = c;
	}
	if ('\n' != c_prior)
	{
		rows++;
	}

	int max_square_length = (rows < cols) ? rows : cols;
	int num_squares = 0;

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			for (int length = 1; length < max_square_length; length++)
			{
				for (int rotation = 0; rotation < length; rotation++)
				{
					char tl_corner = read_grid(grid, rows, cols, r, c + rotation);
					char tr_corner = read_grid(grid, rows, cols, r + rotation, c + length);
					char bl_corner = read_grid(grid, rows, cols, r + length - rotation, c);
					char br_corner = read_grid(grid, rows, cols, r + length, c + length - rotation);

					if ('#' == tl_corner && '#' == tr_corner && '#' == bl_corner && '#' == br_corner)
					{
						num_squares++;
					}
				}
			}
		}
	}

	printf("%d\n", num_squares);
}
