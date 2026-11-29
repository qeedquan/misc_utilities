/*

https://en.wikipedia.org/wiki/Minimum_bounding_rectangle
https://en.wikipedia.org/wiki/Minimum_bounding_box

*/

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <float.h>

typedef struct {
	float x, y, z;
} Vec3;

typedef struct {
	Vec3 min;
	Vec3 max;
} Box;

void
push_vertex(float, float, float)
{
}

Box
get_bounding_box(Vec3 *p, size_t n)
{
	Box b;
	size_t i;

	memset(&b, 0, sizeof(b));
	if (n == 0)
		return b;

	b.min.x = b.min.y = b.min.z = FLT_MAX;
	b.max.x = b.max.y = b.max.z = -FLT_MAX;
	for (i = 0; i < n; i++) {
		b.min.x = fmin(b.min.x, p[i].x);
		b.min.y = fmin(b.min.y, p[i].y);
		b.min.z = fmin(b.min.z, p[i].z);
		b.max.x = fmax(b.max.x, p[i].x);
		b.max.y = fmax(b.max.y, p[i].y);
		b.max.z = fmax(b.max.z, p[i].z);
	}
	return b;
}

void
draw_bounding_box(Box b)
{
	// top
	push_vertex(b.min.x, b.max.y, b.min.z);
	push_vertex(b.min.x, b.max.y, b.max.z);

	push_vertex(b.min.x, b.max.y, b.min.z);
	push_vertex(b.max.x, b.max.y, b.min.z);

	push_vertex(b.max.x, b.max.y, b.min.z);
	push_vertex(b.max.x, b.max.y, b.max.z);

	push_vertex(b.min.x, b.max.y, b.max.z);
	push_vertex(b.max.x, b.max.y, b.max.z);

	// bottom
	push_vertex(b.min.x, b.min.y, b.min.z);
	push_vertex(b.min.x, b.min.y, b.max.z);

	push_vertex(b.min.x, b.min.y, b.min.z);
	push_vertex(b.max.x, b.min.y, b.min.z);

	push_vertex(b.max.x, b.min.y, b.min.z);
	push_vertex(b.max.x, b.min.y, b.max.z);

	push_vertex(b.min.x, b.min.y, b.max.z);
	push_vertex(b.max.x, b.min.y, b.max.z);

	// sides
	push_vertex(b.min.x, b.min.y, b.min.z);
	push_vertex(b.min.x, b.max.y, b.min.z);

	push_vertex(b.max.x, b.min.y, b.min.z);
	push_vertex(b.max.x, b.max.y, b.min.z);

	push_vertex(b.min.x, b.min.y, b.max.z);
	push_vertex(b.min.x, b.max.y, b.max.z);

	push_vertex(b.max.x, b.min.y, b.max.z);
	push_vertex(b.max.x, b.max.y, b.max.z);
}

int
main()
{
	return 0;
}
