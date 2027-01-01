#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n;
vector<int> a[N];
int diff(int i)
{
    if (i < 1 || i >= n)
        return 0;
    return a[i].back() != a[i + 1].back();
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[i].push_back(x);
    }
    int ans = 1;
    for (int i = 1; i < n; ++i)
        ans += diff(i);
    while (q--)
    {
        int op, i;
        cin >> op >> i;
        ans -= diff(i - 1) + diff(i);
        if (op == 1)
        {
            int c;
            cin >> c;
            a[i].push_back(c);
        }
        else if (a[i].size() > 1)
            a[i].pop_back();
        ans += diff(i - 1) + diff(i);
        cout << ans << "\n";
    }
}
