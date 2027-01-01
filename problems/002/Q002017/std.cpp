#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long v = 0, tot = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        int b, a;
        scanf("%d%d", &b, &a);
        v = (v * b + a) % m;
        tot = tot * b % m;
    }
    cout << v << ' ' << (tot + m - v) % m;
}
