#include <bits/stdc++.h>
using namespace std;
const int N = 300005;
int q[2][N], l[2], r[2], e[N];
long long f[N];
int main()
{
    int n, c;
    cin >> n >> c >> e[0];
    q[c][r[c]++] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d%d%d", &c, &e[i], &w);
        int d = c ^ 1;
        while (l[d] < r[d] && e[q[d][l[d]]] < i)
            ++l[d];
        if (l[d] == r[d])
        {
            if (i == n)
                cout << "Impossible";
            continue;
        }
        f[i] = f[q[d][l[d]]] + w;
        while (l[c] < r[c] && f[q[c][r[c] - 1]] <= f[i])
            --r[c];
        q[c][r[c]++] = i;
        if (i == n)
            cout << f[i];
    }
}
