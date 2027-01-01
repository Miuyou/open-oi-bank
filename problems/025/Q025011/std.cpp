#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int &x : a)
        cin >> x;
    for (int &x : b)
        cin >> x;
    int p = mismatch(b.begin(), b.end(), a.begin()).first - b.begin();
    int s = mismatch(b.rbegin(), b.rend(), a.rbegin()).first - b.rbegin();
    int k = n - m, ans = 0;
    for (int l = 0; l < n;)
    {
        int r = is_sorted_until(a.begin() + l, a.end()) - a.begin();
        ans += max(0, min(p, r - k) - max(l, m - s) + 1);
        l = r;
    }
    cout << ans;
}
