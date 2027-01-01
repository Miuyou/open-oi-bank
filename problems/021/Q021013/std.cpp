#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 100000;
long long f[V + 1], d[N];
void add(int l, int r, int w)
{
    d[l] += w;
    d[r + 1] -= w;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int w, c;
        cin >> w >> c;
        f[w] += c;
    }
    int p = 1;
    long long base = 0;
    for (int w = 0; w <= V; ++w)
    {
        base += f[w] / k * w;
        int b = f[w] % k;
        if (!b)
            continue;
        int r = p + b - 1;
        if (r <= k)
            add(p, r, w);
        else
        {
            add(p, k, w);
            add(1, r - k, w);
        }
        p = (p - 1 + b) % k + 1;
    }
    for (int i = 1; i <= k; ++i)
    {
        d[i] += d[i - 1];
        cout << base + d[i] << (i == k ? '\n' : ' ');
    }
}
