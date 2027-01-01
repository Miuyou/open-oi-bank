#include <bits/stdc++.h>
using namespace std;
int b[200010], a[200010], c[200010];
set<int> x, y;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        if (b[i] > b[i - 1])
        {
            a[i] = c[i] = b[i];
            for (int j = b[i - 1] + 1; j < b[i]; ++j)
            {
                x.insert(j);
                y.insert(j);
            }
        }
        else
        {
            if (b[i] < b[i - 1] || x.empty())
            {
                cout << -1;
                return 0;
            }
            a[i] = *x.begin();
            c[i] = *y.rbegin();
            x.erase(x.begin());
            y.erase(prev(y.end()));
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
    for (int i = 1; i <= n; ++i)
        cout << c[i] << (i == n ? '\n' : ' ');
}
