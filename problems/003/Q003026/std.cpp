#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, p;
    scanf("%d%d", &n, &p);
    map<int, int> coef;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        long long e;
        scanf("%d%lld", &a, &e);
        int r = e ? 1 + (e - 1) % (p - 1) : 0;
        coef[r] = (coef[r] + a) % p;
    }
    int deg = -1, cnt = 0;
    for (auto [i, v] : coef)
        if (v)
        {
            deg = i;
            ++cnt;
        }
    printf("%d %d\n", deg, cnt);
}
