#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct array array;
struct array
{
	size_t i;
	size_t capacity;
	char* buffer;
};

int main()
{
	array line = { 0, 16, calloc(16, sizeof(char)) };
	int total_instructions = 0;

	for (char c; EOF != (c = getchar());)
	{
		if ('\n' == c)
		{
			continue;
		}

		line.buffer[0] = c;
		line.i = 1;

		for (; EOF != (c = getchar()) && '\n' != c;)
		{
			bool needs_expansion = line.capacity <= line.i;

			if (needs_expansion)
			{
				size_t expanded_capacity = 2 * line.capacity;
				char* expanded_buffer = realloc(line.buffer, sizeof(char) * expanded_capacity);

				line.capacity = expanded_capacity;
				line.buffer = expanded_buffer;
			}
			line.buffer[line.i] = c;
			line.i++;
		}

		size_t max_pattern_length = line.i;

		for (size_t length = 1; length <= max_pattern_length; length++)
		{
			for (size_t pattern = 0; pattern < length; pattern++)
			{
				char pattern_c = line.buffer[pattern];
				size_t pattern_i = pattern;

				for (; pattern_i < line.i; pattern_i += length)
				{
					char should_equal_pattern_c = line.buffer[pattern_i];

					if ('?' == should_equal_pattern_c || pattern_c == should_equal_pattern_c);
					else if ('?' == pattern_c && pattern_c != should_equal_pattern_c)
					{
						pattern_c = should_equal_pattern_c;
					}
					else
					{
						goto next_length;
					}
				}
			}

			int min_pattern_length = length;

			total_instructions += min_pattern_length;
			break;

next_length:
			;
		}
	}

	printf("total: %d\n", total_instructions);
}
