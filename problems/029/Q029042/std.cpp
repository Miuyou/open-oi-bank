#include <bits/stdc++.h>
using namespace std;
const int N = 250 + 10;
int n, p[N], a[N][N];
void work(bool adj)
{
    int b[N], sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        b[i] = p[i];
        sum += a[b[i]][i];
    }
    while (true)
    {
        int gain = 0, x = 0, y = 0;
        for (int i = 1; i < n; ++i)
        {
            int r = adj ? i + 1 : n;
            for (int j = i + 1; j <= r; ++j)
            {
                int u = b[i], v = b[j];
                int d = a[u][j] + a[v][i] - a[u][i] - a[v][j];
                if (d > gain)
                {
                    gain = d;
                    x = i;
                    y = j;
                }
            }
        }
        if (!gain)
            break;
        swap(b[x], b[y]);
        sum += gain;
    }
    cout << sum;
    for (int i = 1; i <= n; ++i)
        cout << " " << b[i];
    cout << "\n";
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= n; ++j)
            a[i][j] = s[j - 1] - '0';
    }
    work(true);
    work(false);
}
