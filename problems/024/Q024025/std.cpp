#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, b, last[N];
vector<int> a[N];
bool check(int c)
{
    fill(last + 1, last + n + 1, 0);
    int cnt = 1, sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        if ((int)a[i].size() > c)
            return false;
        for (int x : a[i])
        {
            if (last[x] != cnt)
            {
                last[x] = cnt;
                ++sum;
            }
        }
        if (sum > c)
        {
            if (++cnt > (1 << b))
                return false;
            sum = a[i].size();
            for (int x : a[i])
                last[x] = cnt;
        }
    }
    return true;
}
int main()
{
    cin >> n >> m >> b;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int x;
            cin >> x;
            a[i].push_back(x);
        }
    }
    int l = 0, r = n;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
