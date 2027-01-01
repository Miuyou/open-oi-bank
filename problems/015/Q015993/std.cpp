#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int first[N][2];
vector<int> pos[N];
int main()
{
    int m, q;
    string s;
    cin >> m >> q >> s;
    int add[2] = {}, w = 1 % m;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        add[0] = (add[0] * 10 + s[i] - '0') % m;
        add[1] = (add[1] * 10 + s[s.size() - 1 - i] - '0') % m;
        w = w * 10 % m;
    }
    int r = 0, t = 0;
    while (!first[r][t % 2])
    {
        first[r][t % 2] = t + 1;
        r = (1LL * r * w + add[t % 2]) % m;
        pos[r].push_back(++t);
    }
    int h = first[r][t % 2] - 1;
    while (q--)
    {
        int x;
        ll k;
        cin >> x >> k;
        int a = upper_bound(pos[x].begin(), pos[x].end(), h) - pos[x].begin();
        int b = (int)pos[x].size() - a;
        if (k <= a)
            cout << pos[x][k - 1] << "\n";
        else if (!b)
            cout << -1 << "\n";
        else
        {
            ll z = k - a - 1;
            cout << pos[x][a + z % b] + z / b * (t - h) << "\n";
        }
    }
}
