#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l, r;
long long d[N];
long long get(int i)
{
    if (i < l || i > r)
        return 0;
    long long x = i - l, y = r - i;
    return 1 + x * (x + 1) / 2 + y * (y + 1);
}
void add(int i)
{
    d[i] += get(i) - 3 * get(i - 1) + 3 * get(i - 2) - get(i - 3);
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        cin >> l >> r;
        for (int i = l; i <= l + 2; ++i)
            add(i);
        for (int i = max(l + 3, r + 1); i <= r + 3; ++i)
            add(i);
    }
    for (int j = 1; j <= 3; ++j)
        for (int i = 1; i <= n; ++i)
            d[i] += d[i - 1];
    for (int i = 1; i <= n; ++i)
        cout << d[i] << (i == n ? '\n' : ' ');
}
