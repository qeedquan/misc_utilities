void func()
{
	int a = 1;
	int b = 2;
	int c = 3;
	int d = a;
	float e = a + b + c + d;
}

int main()
{
	func();
	for (int a = 0; a < 100; a++)
		func();

	void (*f)() = func;
	f();

	return 0;
}
