#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long m, p = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        cout << max(0LL, x - p) << ' ';
        p = max(p, x);
    }
    cout << m - p;
}
