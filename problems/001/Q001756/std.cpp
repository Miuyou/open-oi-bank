#include <bits/stdc++.h>
using namespace std;
const int N = 1500000 + 10;
long long d[N];
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int c, h, v;
        scanf("%d%d%d", &c, &h, &v);
        c += n;
        d[c - h + 1] += v;
        d[c + 1] -= 2 * v;
        d[c + h + 1] += v;
    }
    long long k = 0, s = 0, ans = LLONG_MIN;
    int pos = 0;
    for (int i = 1; i <= 2 * n; ++i)
    {
        k += d[i];
        s += k;
        if (i > n && s > ans)
        {
            ans = s;
            pos = i - n;
        }
    }
    cout << ans << " " << pos;
}
