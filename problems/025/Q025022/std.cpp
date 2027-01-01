#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const long long D = 1LL << 36;
int n, b[N];
long long k, a[N], tmp[N];

long long work(int l, int r)
{
    if (l == r)
        return 0;
    int m = (l + r) / 2;
    long long sum = work(l, m) + work(m + 1, r);
    int i = l, j = m + 1, t = l;
    while (i <= m && j <= r)
    {
        if (a[i] < a[j])
            tmp[t++] = a[i++];
        else
        {
            sum += m - i + 1;
            tmp[t++] = a[j++];
        }
    }
    while (i <= m)
        tmp[t++] = a[i++];
    while (j <= r)
        tmp[t++] = a[j++];
    for (i = l; i <= r; ++i)
        a[i] = tmp[i];
    return sum;
}

bool check(long long m)
{
    for (int i = 1; i <= n; ++i)
        a[i] = (D - m) * i + m * b[i];
    return work(1, n) >= k;
}

int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    if (!check(D))
    {
        cout << "-1 -1";
        return 0;
    }
    long long l = 0, r = D;
    while (l + 1 < r)
    {
        long long m = (l + r) / 2;
        if (check(m))
            r = m;
        else
            l = m;
    }
    for (int q = 1; q <= 2 * n; ++q)
    {
        long long p = r * q / D;
        if (p * D > l * q)
        {
            cout << p << " " << q;
            break;
        }
    }
}
