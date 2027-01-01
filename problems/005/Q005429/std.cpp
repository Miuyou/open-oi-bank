#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], f[30][N], st[N], top;
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; i; --i)
    {
        while (top && a[st[top]] <= a[i])
            --top;
        f[0][i] = st[top];
        st[++top] = i;
    }
    for (int i = 1; i < 30; ++i)
        for (int j = 1; j <= n; ++j)
            f[i][j] = f[i - 1][f[i - 1][j]];
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        for (int i = 0; i < 30; ++i)
            if (k >> i & 1)
                x = f[i][x];
        cout << x << "\n";
    }
}
