#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
int a[N], d[N];
int main()
{
    int m, n, ans = 0;
    cin >> m >> n;
    fill(a, a + m, -1);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int p = x % m, k = 0;
        while (a[p] != -1)
        {
            if (k > d[p])
            {
                swap(x, a[p]);
                swap(k, d[p]);
                ans++;
            }
            k++;
            p = (p + 1) % m;
        }
        a[p] = x;
        d[p] = k;
    }
    cout << ans << "\n";
    for (int i = 0; i < m; ++i)
        cout << a[i] << " ";
}
