#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N];
void answer(long long p, long long q)
{
    long long d = gcd(p, q);
    cout << p / d << " " << q / d;
}
int d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int l, r;
        cin >> l >> r;
        ++d[l];
        --d[r + 1];
    }
    long long c = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        c += d[i];
        s += c * c * a[i] * (10 - a[i]);
    }
    answer(s, 100);
}
