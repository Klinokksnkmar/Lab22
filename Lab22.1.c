#define _CRT_SECURE_NO_DEPRECATE 
#define SCREENW 60
#define SCREENH 40
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>

typedef double (*TFun)(double);

double func_Y(double x)
{
	if (x > 0)
	{
		return log(fabs(sqrt(pow(x, 3.0))));
	}
	else
	{ 
		return NAN;//nan - not a number 
	}
}
double func_V(double x)
{
	if (x > 1)
	{
		double t = tan(x * x - 1);
		if (t >= 0)
		{
			return sqrt(t);
		}
		else
		{
			return NAN;
		}
	}
	else if (x >= 0 && x <= 1)
	{
		return -2.0 * x;
	}
	else
	{
		return exp(cos(x));
	}
}
double func_S(double x)
{
	double a = (x - 1) / (x + 1);
	return a + (1.0 / 3.0) * pow(a, 3.0) + (1.0 / 5.0) * pow(a, 5.0) + (1.0 / 7.0) * pow(a, 7.0);
}
void print_table(TFun f, double xn, double xk, double h)
{
	if (h == 0)
	{
		printf("Ошибка. Шаг не может равняться нулю:(\n");
		return;
	}

	if ((xk > xn && h < 0) || (xk < xn && h>0));
	{
		printf("Ошибка. Направление шага не совпадает с интервалом/промежутком\n");
		return;
	}

	printf("\n-------------------\n");
	printf("|   x   |    f(x)   |\n");
	printf("-------------------\n");

	double x = xn;
	while ((h > 0 && x <= xk) || (h < 0 && x >= xk))
	{
	printf("| %.4lf | %.4lf |\n", x, f(x));
	x += h;
	}
	printf("-------------------\n");
}
void plot(double x0, double x1, TFun f)//void plot взято из примера в задании
{
	char screen[SCREENW][SCREENH];
	double x, y[SCREENW];
    double ymin = 0, ymax = 0;
    double hx, hy;
    int i, j;
	int xz, yz;

	hx = (x1 - x0) / (SCREENW - 1);
	for (i = 0, x = x0;i < SCREENW; ++i, x += hx) {
		y[i] = f(x); //расчет значений функции для каждой точки поля вывода графика
		if (isnan(y[i])) continue;//чтобы пропустить nan, является ли значение числом
		if (y[i] < ymin) ymin = y[i];
		if (y[i] > ymax) ymax = y[i];
	}

	hy = (ymax - ymin) / (SCREENH - 1);
	yz = (int)floor(ymax / hy + 0.5);
	xz = (int)floor((0. - x0) / hx + 0.5);
	//построение осей и заполнение массива отображения пробелами
	for (j = 0;j < SCREENH; ++j)

		for (i = 0;i < SCREENW; ++i) {
			if (j == yz && i == xz) screen[i][j] = '+';
			else if (j == yz) screen[i][j] = '-';
			else if (i == xz) screen[i][j] = '|';
			else screen[i][j] = ' ';
		}
	//определение положения значения функции на поле вывода
	for (i = 0;i < SCREENW; ++i) {
		if (isnan(y[i])) continue;
		j = (int)floor((ymax - y[i]) / hy + 0.5);
		screen[i][j] = '*';
	}
	//печать массива символов
	for (j = 0;j < SCREENH; ++j) {
		for (i = 0;i < SCREENW; ++i)  putchar(screen[i][j]);
		putchar('\n');
	}
}

int calculate(TFun prtf, double* x, int n)//TFun prtf указатель на функцию, double *x указатель на double 
{
	int count = 0;
	for (int i = 0; i < n; i++)
		if (prtf(x[i]) > 0)//x[i] берем i-ый элемент, prtf вызываем функцию по указателю в этой точке
			count++;
	return count;
}

int main()
{
	setlocale(LC_CTYPE, "RUS");

	int choice, func_choice;
	double x, xn, xk, h;

	while (1)
	{
		printf("===Меню===\n");
		printf("1. Вычислить\n");
		printf("2. Табулировать\n");
		printf("3. График\n");
		printf("4. Определить кол-во положительных значений функций\n");
		printf("5. Выход\n");
		scanf("%d", &choice);
		if (choice == 5)
			break;
		if (choice >= 1 && choice <= 4)
		{
			printf("Функция (1-Y(x), 2- V(x), 3 - S(x): ");
			scanf("%d", &func_choice);
			TFun f = (func_choice == 1) ? func_Y : (func_choice == 2) ? func_V : func_S;
			if (choice >= 1 && choice <= 3)
			{
			switch (choice)
			{
			case 1:
				printf("Введите x: ");
				scanf("%lf", &x);
				printf("Результат: %.4lf\n", f(x));
				break;
			case 2:
				printf("xn,xk,h: ");
				scanf("%lf %lf %lf", &xn, &xk, &h);
				print_table(f, xn, xk, h);
				break;
			case 3:
				printf("xn, xk,h: ");
				scanf("%lf %lf %lf", &xn, &xk, &h);
				plot(xn, xk, f);
				break;
			}
			}
				else if (choice == 4)
			{
				int n;
				printf("Введите кол-во точек (n), которые нужно взять\n");
				scanf("%d", &n);
				printf("xn,xk: ");
				scanf("%lf %lf", &xn, &xk);
            if (n < 2)
			{
				printf("Минимум 2 точки :(\n");
				continue;
			}
				double* arr = (double*)malloc(n * sizeof(double));//malloc выделение памяти по массив из n чисел
				if (arr == NULL)//проверяем результат 
				{
					printf("Ошибка\n");
					continue;
				}

				double step = (xk - xn) / (n - 1);
				
				for (int i = 0;i < n; i++)
					arr[i] = xn + i * step;//цикл заполнения 
				int c = calculate(f, arr, n);
				printf("Кол-во положительных значений: %d\n", c);

				free(arr);//возвращаем память системе, обязательно с malloc
			}
			}
		}
	return  0;
}
