/*

http://dmitry.baranovskiy.com/sine.html

*/

#define GLM_ENABLE_EXPERIMENTAL
#include <iostream>
#include <print>
#include <glm/gtx/string_cast.hpp>

using namespace glm;
using namespace std;

float remap(float x, float a, float b, float c, float d)
{
	float t = (x - a) / (b - a);
	return mix(c, d, t);
}

float cube(float x)
{
	return x * x * x;
}

float sqr(float x)
{
	return x * x;
}

// t is [0-1]
vec3 bezier3(vec3 p0, vec3 p1, vec3 p2, vec3 p3, float t)
{
	float a = cube(1 - t);
	float b = 3 * sqr(1 - t) * t;
	float c = 3 * (1 - t) * sqr(t);
	float d = cube(t);
	return (a * p0) + (b * p1) + (c * p2) + (d * p3);
}

// t is [0-1]
vec3 bezier_sine_max_to_min(float t)
{
	vec3 p0 = vec3{ 0, 1, 0 };
	vec3 p1 = vec3{ M_PI - 2, 1, 0 };
	vec3 p2 = vec3{ 2, -1, 0 };
	vec3 p3 = vec3{ M_PI, -1, 0 };
	return bezier3(p0, p1, p2, p3, t);
}

// t is [0, 2*pi]
float bezier_sin(float t)
{
	vec3 v = {};
	if (t < M_PI / 2)
		t = remap(t, 0, M_PI / 2, 0.5, 0);
	else if (t < M_PI)
		t = remap(t, M_PI / 2, M_PI, 0, 0.5);
	else if (t < 3 * M_PI / 2)
		t = remap(t, M_PI, 3 * M_PI / 2, 0.5, 1);
	else
		t = remap(t, 3 * M_PI / 2, 2 * M_PI, 1, 0.5);
	v = bezier_sine_max_to_min(t);
	return v.y;
}

int main()
{
	float max_error = 0.0;
	for (float t = 0; t <= 2 * M_PI; t += 0.01)
	{
		float y0 = sin(t);
		float y1 = bezier_sin(t);
		max_error = fmax(max_error, fabs(y0 - y1));
		printf("%f %f %f | %f\n", t, y0, y1, fabs(y0 - y1));
	}
	printf("Max Error: %f\n", max_error);
	return 0;
}
