#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, r, m;
    cin >> n >> r >> m;
    long long x = 0;
    for (int i = n; i >= 0; --i)
    {
        int a;
        scanf("%d", &a);
        x = ((x * r + a) % m + m) % m;
        printf("%lld%c", x, i > 1 ? ' ' : '\n');
    }
}
