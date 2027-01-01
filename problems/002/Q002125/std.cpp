#include <bits/stdc++.h>
using namespace std;
int last[1 << 16];
int main()
{
    int n, k, g, p = 0, lo = 0, ans = 0;
    cin >> n >> k >> g;
    fill(last, last + (1 << 16), -1);
    last[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p ^= x;
        if (last[p ^ k] >= lo)
        {
            ++ans;
            lo = i + g;
        }
        last[p] = i;
    }
    cout << ans;
}
