#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    set<int> f, g;
    int j = n + 1;
    while (j > 1 && !g.count(a[j - 1]))
        g.insert(a[--j]);
    if (j == 1)
    {
        cout << "0 0 0";
        return 0;
    }
    int l = 1, r = j - 1;
    for (int i = 1; i <= n; ++i)
    {
        if (!f.insert(a[i]).second)
            break;
        while (j <= n && g.count(a[i]))
            g.erase(a[j++]);
        if (j - i - 1 < r - l + 1)
        {
            l = i + 1;
            r = j - 1;
        }
    }
    cout << r - l + 1 << " " << l << " " << r;
}
