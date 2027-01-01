#include <bits/stdc++.h>
using namespace std;
const int M = 1000000;
bool composite[M + 1];
int nxt[M + 2];
long long sum[M + 1];
int main()
{
    int q;
    cin >> q;
    composite[1] = true;
    for (int i = 2; i <= M / i; ++i)
    {
        if (composite[i])
            continue;
        for (int j = i * i; j <= M; j += i)
            composite[j] = true;
    }
    int last = 0;
    for (int i = 1; i <= M; ++i)
    {
        if (!composite[i])
            last = i;
        sum[i] = sum[i - 1];
        if (last)
            sum[i] += i - last;
    }
    nxt[M + 1] = M + 1;
    for (int i = M; i >= 1; --i)
        nxt[i] = composite[i] ? nxt[i + 1] : i;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int p = nxt[l];
        if (p > r)
            cout << "0 0\n";
        else
            cout << r - p + 1 << " " << sum[r] - sum[p - 1] << "\n";
    }
}
