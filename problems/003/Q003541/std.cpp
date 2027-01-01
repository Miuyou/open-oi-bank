#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int a[N], tag[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    int B = sqrt(n);
    vector<vector<int>> c((n - 1) / B + 1, vector<int>(m));
    for (int i = 0; i < n; ++i)
    {
        scanf("%d", &a[i]);
        c[i / B][a[i]]++;
    }
    while (q--)
    {
        int op, l, r, x, ans = 0;
        scanf("%d%d%d%d", &op, &l, &r, &x);
        l--;
        r--;
        x %= m;
        for (int k = l / B; k <= r / B; ++k)
        {
            int L = k * B, R = min(n - 1, L + B - 1);
            if (l <= L && R <= r)
            {
                if (op == 1)
                    tag[k] = (tag[k] + x) % m;
                else
                    ans += c[k][(x - tag[k] + m) % m];
            }
            else
            {
                for (int i = max(l, L); i <= min(r, R); ++i)
                {
                    if (op == 1)
                    {
                        c[k][a[i]]--;
                        a[i] = (a[i] + x) % m;
                        c[k][a[i]]++;
                    }
                    else if ((a[i] + tag[k]) % m == x)
                        ans++;
                }
            }
        }
        if (op == 2)
            printf("%d\n", ans);
    }
}
