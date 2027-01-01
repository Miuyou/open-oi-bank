#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
long long w[N], b[N];
int q[N];
long long val(int i, long long x)
{
    return b[i] - w[i] * x;
}
bool bad(int i, int j, int k)
{
    return (__int128)(b[j] - b[i]) * (w[k] - w[j]) >= (__int128)(b[k] - b[j]) * (w[j] - w[i]);
}
int main()
{
    int n;
    cin >> n;
    int l = 0, r = 1;
    long long s = 0, f = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t, a, c;
        cin >> t >> a >> c;
        w[i] = w[i - 1] + a;
        s += t * a;
        while (l + 1 < r && val(q[l + 1], t) <= val(q[l], t))
            ++l;
        f = t * w[i] - s + c + val(q[l], t);
        b[i] = f + s;
        if (l < r && w[q[r - 1]] == w[i])
        {
            if (b[q[r - 1]] <= b[i])
                continue;
            --r;
        }
        while (l + 1 < r && bad(q[r - 2], q[r - 1], i))
            --r;
        q[r++] = i;
    }
    cout << f;
}
