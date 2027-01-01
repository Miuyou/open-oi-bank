#include <bits/stdc++.h>
using namespace std;
const int N = 600 + 10;
int d[N], a[N], cnt;
bool g[N][N];
char s[N];
bool cmp(int x, int y)
{
    return d[x] > d[y];
}
void add(int x, int y)
{
    --d[x];
    --d[y];
    ++cnt;
    g[x][y] = true;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    cin >> (s + 2);
    for (int i = 2; i <= n; ++i)
    {
        if (s[i] == '+')
            add(1, i);
    }
    for (int i = 1; i <= n; ++i)
    {
        int k = 0;
        for (int j = i + 1; j <= n; ++j)
        {
            if (d[j] > 0 && (i != 1 || s[j] == '?'))
                a[++k] = j;
        }
        if (d[i] < 0 || d[i] > k)
        {
            cout << "NO";
            return 0;
        }
        sort(a + 1, a + k + 1, cmp);
        int need = d[i];
        for (int j = 1; j <= need; ++j)
            add(i, a[j]);
    }
    cout << cnt << "\n";
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (g[i][j])
                printf("%d %d\n", i, j);
        }
    }
}
