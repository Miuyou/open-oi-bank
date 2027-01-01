#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long double len = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        long double q = p / 100.0L;
        ans += q * (2 * len + 1);
        len = q * (len + 1);
    }
    printf("%.12Lf\n", ans);
}
