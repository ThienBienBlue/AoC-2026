#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct edges
{
	int edges[4];
};

struct array_edges
{
	size_t length;
	size_t capacity;
	struct edges* buffer;
};

struct array_edges add_edge(struct array_edges array, int node, int edge)
{
	if (array.capacity <= (size_t)node)
	{
		size_t expanded_capacity = 2 * array.capacity;
		for (; expanded_capacity <= (size_t)node; expanded_capacity *= 2) {}
		struct edges* expanded_buffer = realloc(array.buffer, sizeof(struct edges) * expanded_capacity);

		for (size_t i = array.capacity; i < expanded_capacity; i++)
		{
			expanded_buffer[i] = (struct edges){ 0 };
		}

		array.capacity = expanded_capacity;
		array.buffer = expanded_buffer;
	}

	for (size_t i = 0; i < 4; i++)
	{
		if (0 == array.buffer[node].edges[i])
		{
			array.buffer[node].edges[i] = edge;
			break;
		}
	}
	if (array.length < (size_t)node)
	{
		array.length = (size_t)node;
	}

	return array;
}

struct array_edges input()
{
	struct array_edges array = { 0, 16, calloc(16, sizeof(struct edges)) };

	for (char c; EOF != (c = getchar()); c++)
	{
		if ('\n' == c)
		{
			continue;
		}

		int node = c - '0';

		for (; EOF != (c = getchar()) && '-' != c; c++)
		{
			node = 10 * node + (c - '0');
		}

		if (EOF == c)
		{
			printf("Input cut off for number %d\n", node);
			exit(1);
		}

		int edge_to = 0;

		for (; EOF != (c = getchar()); c++)
		{
			if (c == '\n')
			{
				array = add_edge(array, node, edge_to);
				array = add_edge(array, edge_to, node);
				break;
			}
			else if (c == ',')
			{
				array = add_edge(array, node, edge_to);
				array = add_edge(array, edge_to, node);
				edge_to = 0;
			}
			else
			{
				edge_to = 10 * edge_to + (c - '0');
			}
		}
	}

	return array;
}

struct array_int
{
	size_t length;
	size_t capacity;
	int* buffer;
};

struct array_int queue_up(struct array_int array, bool* visited, int val)
{
	if (visited[val])
	{
		return array;
	}

	if (array.capacity <= array.length)
	{
		size_t expanded_capacity = 2 * array.capacity;
		int* expanded_buffer = realloc(array.buffer, sizeof(int) * expanded_capacity);

		array.capacity = expanded_capacity;
		array.buffer = expanded_buffer;
	}
	array.buffer[array.length] = val;
	array.length++;
	visited[val] = true;

	return array;
}

int main()
{
	struct array_edges graph = input();
	bool* visited = calloc(graph.length, sizeof(bool));
	struct array_int bfs = { 0, 16, calloc(16, sizeof(int)) };
	struct array_int bfs_next = { 0, 16, calloc(16, sizeof(int)) };
	int last_visited;

	for (int node = 0; node < (int)graph.length; node++)
	{
		int edges; for (edges = 0; edges < 4 && 0 != graph.buffer[node].edges[edges]; edges++);

		if (2 == edges)
		{
			bfs = queue_up(bfs, visited, node);
		}
	}
	for (; 0 < bfs.length;)
	{
		bfs_next.length = 0;

		for (size_t i = 0; i < bfs.length; i++)
		{
			int node = bfs.buffer[i];

			for (size_t j = 0; j < 4 && 0 < graph.buffer[node].edges[j]; j++)
			{
				bfs_next = queue_up(bfs_next, visited, graph.buffer[node].edges[j]);
			}

			last_visited = node;
		}

		struct array_int swap = bfs;
		bfs = bfs_next;
		bfs_next = swap;
	}

	printf("%d\n", last_visited);
}
