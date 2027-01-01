#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 5;
int p[N], g[N][26];
char s[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
        {
            int t = p[i - 1] + 1;
            for (int c = 0; c < k; ++c)
                g[i][c] = g[t][c];
            g[i][s[t] - 'a'] = t;
        }
        int c = 0;
        while (c < k && g[i][c] != p[i])
            ++c;
        if (c == k)
        {
            cout << "-1\n";
            return 0;
        }
        s[i] = char('a' + c);
    }
    cout << (s + 1) << "\n";
}
