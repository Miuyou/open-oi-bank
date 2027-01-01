#include <bits/stdc++.h>
using namespace std;
int a[5010];
long long work(int k, int x)
{
    int l = 1, r = k - 1;
    long long ans = 0;
    while (l < r)
    {
        if (a[l] + a[r] >= x)
        {
            ans += r - l;
            r--;
        }
        else
            l++;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    long long s = 0, t = 0;
    for (int i = 3; i <= n; ++i)
    {
        s += work(i, a[i] + 1);
        t += work(i, a[i]);
    }
    cout << s << " " << t - s;
}
