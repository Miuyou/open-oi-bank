#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
const int M = 5000 + 10;
int a[M], b[M], fst[N], snd[N], pos[N], path[N];
long long f[M], bal[N], d;
long long rem(int i)
{
    return (f[i] % d + d) % d;
}
void record(int x, int i)
{
    if (!fst[x])
        fst[x] = i;
    else
        snd[x] = i;
}
bool adjust(int n, int m)
{
    fill(fst, fst + n + 1, 0);
    fill(snd, snd + n + 1, 0);
    fill(pos, pos + n + 1, -1);
    int x = 0;
    for (int i = 1; i <= m; ++i)
    {
        if (!rem(i))
            continue;
        record(a[i], i);
        record(b[i], -i);
        x = a[i];
    }
    if (!x)
        return false;
    int len = 0, last = 0;
    while (pos[x] < 0)
    {
        pos[x] = len;
        int i = fst[x] == -last ? snd[x] : fst[x];
        path[len++] = i;
        x = i > 0 ? b[i] : a[-i];
        last = i;
    }
    long long z = d;
    for (int j = pos[x]; j < len; ++j)
    {
        int i = path[j];
        z = min(z, i > 0 ? d - rem(i) : rem(-i));
    }
    for (int j = pos[x]; j < len; ++j)
    {
        int i = path[j];
        f[abs(i)] += i > 0 ? z : -z;
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m >> d;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i] >> b[i] >> f[i];
        bal[a[i]] -= f[i];
        bal[b[i]] += f[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        a[m + i] = i;
        b[m + i] = n + 1;
        f[m + i] = bal[i];
    }
    while (adjust(n + 1, n + m))
    {
    }
    for (int i = 1; i <= m; ++i)
        cout << f[i] / d << (i == m ? '\n' : ' ');
}
