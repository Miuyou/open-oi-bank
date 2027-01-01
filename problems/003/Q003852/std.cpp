#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long double total = 0, p = 0, cost = 0;
    while (n--)
    {
        int w, a, b, c, d;
        scanf("%d%d%d%d%d", &w, &a, &b, &c, &d);
        long double t = (100 - a) / 100.0L;
        total += w;
        p += w * (a + t * b) / 100;
        cost += w * (c + t * d);
    }
    printf("%.15Lf %.15Lf\n", p / total, cost / total);
}
