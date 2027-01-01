#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], l[N], r[N], ans[N], last[N];
int main()
{
    int n;
    cin >> n;
    vector<int> cur;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        l[i] = i - 1;
        r[i] = i + 1;
        if (i > 1 && i < n)
            cur.push_back(i);
    }
    for (int h = 1; !cur.empty(); ++h)
    {
        vector<int> del;
        for (int i : cur)
        {
            if (2 * a[i] == a[l[i]] + a[r[i]])
            {
                ans[i] = h;
                del.push_back(i);
            }
        }
        cur.clear();
        for (int i : del)
        {
            int x = l[i], y = r[i];
            r[x] = y;
            l[y] = x;
            for (int j : {x, y})
            {
                if (j == 1 || j == n || ans[j] || last[j] == h)
                    continue;
                last[j] = h;
                cur.push_back(j);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? "\n" : " ");
}
