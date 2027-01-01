#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int p = i;
        for (int j = i + 1; j <= n; ++j)
            if (a[j] < a[p])
            {
                p = j;
                ++ans;
            }
        swap(a[i], a[p]);
    }
    cout << ans;
}
