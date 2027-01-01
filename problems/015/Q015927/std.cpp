#include <bits/stdc++.h>
using namespace std;
const int M = 200000;
int p[M + 1], cnt[M + 1];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= M; ++i)
    {
        if (p[i])
            continue;
        for (int j = i; j <= M; j += i)
            p[j] = i;
    }
    int total = 0, h = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        while (x > 1)
        {
            int d = p[x];
            ++cnt[d];
            ++total;
            h = max(h, cnt[d]);
            x /= d;
        }
    }
    while (q--)
    {
        int k;
        cin >> k;
        cout << max(h, (total + k - 1) / k) << "\n";
    }
}
