#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    int ans = count(s.begin(), s.end(), '1');
    vector<int> a;
    while (q--)
    {
        int k;
        cin >> k;
        a.clear();
        while (k--)
        {
            int u, v;
            cin >> u >> v;
            if (s[u - 1] == '1')
                a.push_back(v - 1);
        }
        for (int v : a)
        {
            if (s[v] == '1')
            {
                s[v] = '0';
                --ans;
            }
            else
            {
                s[v] = '1';
                ++ans;
            }
        }
        cout << ans << "\n";
    }
}
