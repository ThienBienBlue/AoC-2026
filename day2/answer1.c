#include <stdio.h>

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

int main()
{
	int position = 0;
	int distance_traveled = 0;

	for (char c; EOF != (c = getchar());)
	{
		int target = dest(c);

		if (-1 == target)
		{
			continue;
		}

		int diff = (((target - position) % 6) + 6) % 6;
		int distance_to_c = (0 != diff) ? diff : 6;

		distance_traveled += distance_to_c;
		position = target;
	}

	printf("%d\n", distance_traveled);
}
