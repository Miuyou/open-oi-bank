#include <bits/stdc++.h>
using namespace std;
const int V = 1000000;
long long c[V + 1], groups, ways;
long long pick2(long long n)
{
    return n * (n - 1) / 2;
}
long long pick3(long long n)
{
    return n * (n - 1) * (n - 2) / 6;
}
void add(long long t, int k)
{
    groups += t;
    ways += t * k;
}
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++c[x];
        m = max(m, x);
    }
    add(pick3(c[0]), 3);
    add(pick2(c[0]) * (n - c[0]), 2);
    add(pick3(c[1]), 3);
    for (int i = 2; i <= m; ++i)
        add(c[1] * pick2(c[i]), 2);
    for (int x = 2; x * x <= m; ++x)
    {
        if (!c[x])
            continue;
        for (int y = x; x * y <= m; ++y)
        {
            long long p = x == y ? pick2(c[x]) : c[x] * c[y];
            add(p * c[x * y], 1);
        }
    }
    cout << groups << " " << ways << "\n";
}
