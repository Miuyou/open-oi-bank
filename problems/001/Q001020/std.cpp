#include <bits/stdc++.h>
using namespace std;
map<string, int> child[100005];
int main()
{
    int n, tot = 0;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int m = s.size(), u = 0, ans = 0;
        for (int l = 1, r; l < m; l = r + 1)
        {
            r = l;
            while (r < m && s[r] != '/')
                ++r;
            int &v = child[u][s.substr(l, r - l)];
            if (!v)
            {
                v = ++tot;
                ++ans;
            }
            u = v;
        }
        cout << ans << '\n';
    }
}
