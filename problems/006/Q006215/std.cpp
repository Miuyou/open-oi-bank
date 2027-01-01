#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long w[N], a[N], b[N], n;
int m, t, id1[N], id2[N];
int id(long long x)
{
    return x <= m ? id1[x] : id2[n / x];
}
int main()
{
    cin >> n;
    m = sqrt(n);
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        w[++t] = x;
        a[t] = (x - 1) / 4;
        b[t] = (x + 1) / 4;
        if (x <= m)
            id1[x] = t;
        else
            id2[n / x] = t;
    }
    for (int i = 3; i <= m; i += 2)
    {
        int k = id(i - 1), h = id(i);
        if (a[h] == a[k] && b[h] == b[k])
            continue;
        for (int j = 1; j <= t && w[j] >= 1LL * i * i; ++j)
        {
            int q = id(w[j] / i);
            long long x = a[q] - a[k], y = b[q] - b[k];
            if (i % 4 == 3)
                swap(x, y);
            a[j] -= x;
            b[j] -= y;
        }
    }
    cout << a[1] << " " << b[1];
}
