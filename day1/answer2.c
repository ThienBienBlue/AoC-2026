#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Array Array;
struct Array
{
	int* buffer;
	int i;
	int capacity;
};

Array append(Array array, int val)
{
	if (array.i < array.capacity)
	{
		array.buffer[array.i] = val;
		array.i++;
	}
	else
	{
		int expanded_capacity = array.capacity * 2;
		int* expanded_buffer = realloc(array.buffer, sizeof(int) * expanded_capacity);

		expanded_buffer[array.i] = val;
		array.buffer = expanded_buffer;
		array.capacity = expanded_capacity;
		array.i++;
	}

	return array;
}

int int_cmp(void const* a, void const* b)
{
	return *((int const*)a) - *((int const*)b);
}

int remove_least_common_number(Array* array)
{
	qsort(array->buffer, array->i, sizeof(int), int_cmp);

	int number = array->buffer[0];
	int count = array->i;

	int current = array->buffer[0];
	int current_count = 1;

	for (int i = 1; i < array->i; i++)
	{
		int num = array->buffer[i];

		if (num == current)
		{
			current_count++;
		}
		else
		{
			if (current_count < count)
			{
				number = current;
				count = current_count;
			}
			current = num;
			current_count = 1;
		}
	}
	if (current_count < count)
	{
		number = current;
	}

	for (int i = 0; i < array->i; )
	{
		if (number == array->buffer[i])
		{
			array->buffer[i] = array->buffer[array->i - 1];
			array->i--;
		}
		else
		{
			i++;
		}
	}

	return number;
}

int main()
{
	char read_buffer[100] = { 0 };
	Array input = {
		.buffer = calloc(16, sizeof(int)),
		.i = 0,
		.capacity = 16,
	};

	for (; fgets(read_buffer, sizeof(read_buffer), stdin);)
	{
		int number = atoi(read_buffer);

		if (0 != number)
		{
			input = append(input, number);
		}
	}

	int most_common_a = remove_least_common_number(&input);
	int most_common_b = remove_least_common_number(&input);
	int most_common_c = remove_least_common_number(&input);

	printf("%d * %d * %d = %d\n", most_common_a, most_common_b, most_common_c, most_common_a * most_common_b * most_common_c);
}
