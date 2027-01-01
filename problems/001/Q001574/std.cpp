#include <bits/stdc++.h>
using namespace std;
int tim[300010];
string s, w;
bool check(int x)
{
    int j = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        if (tim[i] > x && s[i] == w[j])
            j++;
        if (j == (int)w.size())
            return true;
    }
    return false;
}
int main()
{
    cin >> s >> w;
    int n = s.size();
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        tim[x - 1] = i;
    }
    if (!check(0))
    {
        cout << -1;
        return 0;
    }
    int l = 0, r = n;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
