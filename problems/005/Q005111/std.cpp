#include <bits/stdc++.h>
using namespace std;
int p[200010];
set<int> a;
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x] = i;
    }
    int ans = n + 1, id = 0;
    for (int i = 1; i <= n; ++i)
    {
        a.insert(p[i]);
        if (i > k)
            a.erase(p[i - k]);
        if (i >= k)
        {
            int d = *a.rbegin() - *a.begin() + 1;
            if (d < ans)
            {
                ans = d;
                id = i - k + 1;
            }
        }
    }
    cout << ans << " " << id;
}
