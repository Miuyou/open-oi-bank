#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int d[N], at[N], pre[N];
vector<int> group[N];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    int len = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        int t = lower_bound(d + 1, d + len + 1, x) - d;
        pre[i] = at[t - 1];
        if (t > a)
        {
            vector<int> v;
            for (int j = i; j; j = pre[j])
                v.push_back(j);
            reverse(v.begin(), v.end());
            cout << "U\n";
            for (int j : v)
                cout << j << " ";
            cout << "\n";
            return 0;
        }
        len = max(len, t);
        d[t] = x;
        at[t] = i;
        group[t].push_back(i);
        if ((int)group[t].size() > b)
        {
            cout << "D\n";
            for (int j : group[t])
                cout << j << " ";
            cout << "\n";
            return 0;
        }
    }
}
