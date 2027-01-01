#include <bits/stdc++.h>
using namespace std;
long double a[200005], b[200005];
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i < n; ++i)
    {
        int p;
        scanf("%d", &p);
        long double r = p / 100.0L, d = 1 - (1 - r) * a[i - 1];
        a[i] = r / d;
        b[i] = (1 + (1 - r) * b[i - 1]) / d;
    }
    long double ans = 0;
    for (int i = n - 1; i >= s; --i)
        ans = a[i] * ans + b[i];
    printf("%.12Lf\n", ans);
}
