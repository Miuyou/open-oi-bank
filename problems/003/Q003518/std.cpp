#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, a, b, v[N], q[N];
long long s[N];
bool f[N];
bool check(int x)
{
    int l = 0, r = 0;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = s[i - 1] + v[i] - x;
        int j = i - a;
        if (j >= 0 && f[j])
        {
            while (l < r && s[q[r - 1]] >= s[j])
                --r;
            q[r++] = j;
        }
        while (l < r && q[l] < i - b)
            ++l;
        f[i] = l < r && s[q[l]] <= s[i];
    }
    return f[n];
}
int main()
{
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
        cin >> v[i];
    int l = *min_element(v + 1, v + n + 1);
    int r = *max_element(v + 1, v + n + 1);
    if (!check(l))
    {
        cout << "Impossible";
        return 0;
    }
    while (l < r)
    {
        int mid = l + (r - l + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
