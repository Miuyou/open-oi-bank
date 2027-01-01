#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
vector<int> v[N];
int collect(int x, int p, int d)
{
    if (!d)
        return 1;
    int s = 1;
    for (int y : v[x])
        if (y != p)
            s += collect(y, x, d - 1);
    return s;
}
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (d % 2 == 0)
            ans = max(ans, collect(i, 0, d / 2));
        else
        {
            for (int j : v[i])
            {
                if (j > i)
                    ans = max(ans, collect(i, j, d / 2) + collect(j, i, d / 2));
            }
        }
    }
    cout << n - ans;
}
