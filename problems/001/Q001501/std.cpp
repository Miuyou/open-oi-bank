#include <bits/stdc++.h>
using namespace std;
int a[5010], id[5010];
int main()
{
    int n, t, ans = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    for (int i = 1; i <= t; ++i)
    {
        int p = i;
        for (int j = i + 1; j <= n; ++j)
            if (a[j] < a[p])
                p = j;
        if (i != p)
        {
            swap(a[i], a[p]);
            swap(id[i], id[p]);
            ans++;
        }
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << id[i];
    }
}
