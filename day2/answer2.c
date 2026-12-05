#include <stdio.h>
#include <stdlib.h>

int dest(char c)
{
	switch (c)
	{
	case 'r':
		return 0;
	case 'o':
		return 1;
	case 'y':
		return 2;
	case 'g':
		return 3;
	case 'b':
		return 4;
	case 'v':
		return 5;
	default:
		return -1;
	}
}

int* count(int* counts)
{
	char c = getchar();

	if (EOF != c)
	{
		counts[dest(c)]++;

		return count(counts);
	}
	else
	{
		return counts;
	}
}

int consume_counts(int* counts, int i, int pos, int acc)
{
	if (0 < i)
	{
		int dest = i % 6;

		if (0 < counts[dest])
		{
			int diff = (((dest - pos) % 6) + 6) % 6;
			int dist_pos_to_dest = (0 != diff) ? diff : 6;
			int dist_from_counts = 6 * (counts[dest] - 1);

			return consume_counts(counts, i - 1, dest, acc + dist_pos_to_dest + dist_from_counts);
		}
		else
		{
			return consume_counts(counts, i - 1, pos, acc);
		}
	}
	else
	{
		return acc;
	}
}

int main()
{
	int* roygbv = count(calloc(6, sizeof(int)));
	int answer = consume_counts(roygbv, 6, 0, 0);

	printf("%d\n", answer);
}
