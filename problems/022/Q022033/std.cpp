#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int trans[5][3] = {{1, 3, -1}, {2, 3, -1}, {-1, 3, 0}, {1, 4, -1}, {1, -1, 0}};
string key = "LRP";
int f[5] = {1};
int main()
{
    int n;
    string s;
    cin >> n >> s;
    for (char c : s)
    {
        int g[5] = {};
        for (int i = 0; i < 5; ++i)
        {
            for (int k = 0; k < 3; ++k)
            {
                int j = trans[i][k];
                if (j < 0 || (c != '?' && c != key[k]))
                    continue;
                g[j] = (g[j] + f[i]) % mod;
            }
        }
        copy(g, g + 5, f);
    }
    int ans = 0;
    for (int x : f)
        ans = (ans + x) % mod;
    cout << ans;
}
