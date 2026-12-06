#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum operation_type
{
	append, multiply, divide, replace, octal, backspace
};

typedef struct operation operation;
struct operation
{
	enum operation_type type;
	union {
		int append;
		int multiply;
		int divide;
		struct {
			int from;
			int with;
		} replace;
	};
};

typedef struct array_operation array_operation;
struct array_operation
{
	size_t length;
	size_t capacity;
	operation* buffer;
};

array_operation append_operation(array_operation array, operation val)
{
	bool needs_expansion = array.capacity <= array.length;

	if (needs_expansion)
	{
		size_t expanded_capacity = 2 * array.capacity;
		operation* expanded_buffer = realloc(array.buffer, sizeof(operation) * expanded_capacity);

		array.capacity = expanded_capacity;
		array.buffer = expanded_buffer;
	}
	array.buffer[array.length] = val;
	array.length++;

	return array;
}

array_operation input()
{
	array_operation input = { 0, 16, calloc(16, sizeof(operation)) };
	char line[16];
	size_t i = 0;

	for (char c = 0; EOF != c;)
	{
		i = 0;
		for (c = getchar(); EOF != c && '[' != c; c = getchar()) {}
		for (c = getchar(); EOF != c && ']' != c; c = getchar())
		{
			line[i] = c;
			i++;
		}

		if (i == 1)
		{
			int val = line[0] - '0';

			input = append_operation(input, (operation){ .type = append, .append = val });
		}
		else if (i == 2 && '*' == line[0])
		{
			int val = line[1] - '0';

			input = append_operation(input, (operation){ .type = multiply, .multiply = val });
		}
		else if (i == 2 && '/' == line[0])
		{
			int val = line[1] - '0';

			input = append_operation(input, (operation){ .type = divide, .divide = val });
		}
		else if (i == 4 && '-' == line[1] && '>' == line[2])
		{
			int from = line[0] - '0';
			int with = line[3] - '0';

			input = append_operation(input, (operation){
				.type = replace,
				.replace = {
					.from = from,
					.with = with,
				},
			});
		}
		else if (i == 3)
		{
			input = append_operation(input, (operation){ .type = octal });
		}
		else if (i == 4)
		{
			input = append_operation(input, (operation){ .type = backspace });
		}
	}

	return input;
}

int replace_digit(int val, int from, int with)
{
	if (0 == val && from == 0)
	{
		return with;
	}

	int retval = 0;

	for (int digits_place = 1; digits_place <= val; digits_place *= 10)
	{
		int digit = (val / digits_place) % 10;

		if (digit == from)
		{
			retval += with * digits_place;
		}
		else
		{
			retval += digit * digits_place;
		}
	}

	return retval;
}

int to_octal(int val)
{
	int retval = 0;
	int digits_place = 1;

	for (; 0 < val;)
	{
		int digit = val % 8;
		int next_val = val / 8;

		retval += digit * digits_place;
		digits_place *= 10;
		val = next_val;
	}

	return retval;
}

typedef struct array_int array_int;
struct array_int
{
	size_t length;
	size_t capacity;
	int* buffer;
};

array_int append_int(array_int array, int val)
{
	for (size_t i = 0; i < array.length; i++)
	{
		if (val == array.buffer[i])
		{
			return array;
		}
	}

	bool needs_expansion = array.capacity <= array.length;

	if (needs_expansion)
	{
		size_t expanded_capacity = 2 * array.capacity;
		int* expanded_buffer = realloc(array.buffer, sizeof(int) * expanded_capacity);

		array.capacity = expanded_capacity;
		array.buffer = expanded_buffer;
	}
	array.buffer[array.length] = val;
	array.length++;

	return array;
}

array_int combinations(array_operation operations, int presses, int val, array_int possibilities)
{
	if (presses < 3)
	{
		for (size_t i = 0; i < operations.length; i++)
		{
			operation op = operations.buffer[i];
			int next_val;

			if (append == op.type)
			{
				next_val = 10 * val + op.append;
			}
			else if (multiply == op.type)
			{
				next_val = val * op.multiply;
			}
			else if (divide == op.type)
			{
				next_val = val / op.divide;
			}
			else if (replace == op.type)
			{
				next_val = replace_digit(val, op.replace.from, op.replace.with);
			}
			else if (octal == op.type)
			{
				next_val = to_octal(val);
			}
			else
			{
				next_val = val / 10;
			}

			possibilities = combinations(operations, presses + 1, next_val, possibilities);
		}

		return possibilities;
	}
	else
	{
		return append_int(possibilities, val);
	}
}

int main()
{
	array_operation operations = input();
	array_int possibilities = {
		.length = 0,
		.capacity = 16,
		.buffer = calloc(16, sizeof(int)),
	};

	possibilities = combinations(operations, 0, 0, possibilities);

	int sum = 0;

	for (size_t i = 0; i < possibilities.length; i++)
	{
		sum += possibilities.buffer[i];
	}

	printf("%d\n", sum);
}
