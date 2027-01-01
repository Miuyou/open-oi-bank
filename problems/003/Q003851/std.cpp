#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long double rest = 1, p = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        long double now = rest * x / 1000000000;
        p += now;
        v += i * now;
        rest -= now;
    }
    if (p == 0)
        puts("NA");
    else
        printf("%.15Lf\n", v / p);
}
