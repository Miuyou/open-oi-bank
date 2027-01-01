#include <bits/stdc++.h>
using namespace std;
const int N = 300 + 10;
int n, f[N];
char s[N][N];
bool eq[N][N];

void add(int a, int b, int c)
{
    if (a > b)
        swap(a, b);
    if (b > c)
        swap(b, c);
    if (a > b)
        swap(a, b);
    f[1] = max(f[1], a);
    f[a + 1] = max(f[a + 1], b);
    f[b + 1] = max(f[b + 1], c);
    f[c + 1] = n + 1;
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> (s[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (s[i][i] == '1')
            add(i, i, i);
        for (int j = 1; j <= n; ++j)
            eq[i][j] = s[i][j] == '0' && s[j][i] == '0';
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            for (int k = 1; k <= n; ++k)
            {
                if (s[i][j] == '1' && s[j][k] == '1' && s[i][k] == '0')
                    add(i, j, k);
                if (eq[i][j] && eq[j][k] && !eq[i][k])
                    add(i, j, k);
            }
        }
    }
    if (!f[1])
    {
        cout << "0 0\n";
        return 0;
    }
    int r = 0, ans = n + 1, pos = 0;
    for (int l = 1; l <= n; ++l)
    {
        r = max(r, f[l]);
        if (r > n)
            break;
        if (r - l + 1 < ans)
        {
            ans = r - l + 1;
            pos = l;
        }
    }
    cout << ans << " " << pos << "\n";
}
