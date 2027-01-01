#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        v[i].push_back(i);
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
        sort(v[i].begin(), v[i].end());
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        int l = 0, r = v[x].size();
        if (k > n - r)
        {
            puts("-1");
            continue;
        }
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (v[x][mid] - mid - 1 < k)
                l = mid + 1;
            else
                r = mid;
        }
        printf("%d\n", k + l);
    }
}
