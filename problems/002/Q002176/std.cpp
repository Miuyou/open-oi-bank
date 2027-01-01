#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, s;
    cin >> n >> s;
    long double a = acosl(-1.L) / n;
    long double x = s / (2 + 2 * cosl(a));
    long double b = s - 2 * x;
    printf("%.12Lf %.12Lf\n", x, n * b * b / (2 * tanl(a / 2)));
}
