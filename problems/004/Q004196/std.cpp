#include <bits/stdc++.h>
using namespace std;
int p[110];
bool vis[110];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    long long a = 1, b = 1;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            string t;
            for (int j = i; !vis[j]; j = p[j])
            {
                vis[j] = true;
                t += s[j - 1];
            }
            int d = t.size();
            b = lcm(b, d);
            for (int k = 1; k <= d; ++k)
            {
                bool ok = true;
                for (int j = 0; j < d; ++j)
                    if (t[j] != t[(j + k) % d])
                        ok = false;
                if (ok)
                {
                    a = lcm(a, k);
                    break;
                }
            }
        }
    cout << a << " " << b << "\n";
}
