#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        a[i] = (x % m + m) % m;
    }
    multiset<int> b;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        b.insert((x % m + m) % m);
    }
    for (int i = 1; i <= n; ++i)
    {
        auto it = b.lower_bound(m - a[i]);
        if (it == b.end())
            it = b.begin();
        printf("%d%c", (a[i] + *it) % m, i == n ? '\n' : ' ');
        b.erase(it);
    }
}
