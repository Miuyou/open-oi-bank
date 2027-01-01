#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<int> a(n), b, p;
    for (int &v : a)
        cin >> v;
    b = a;
    sort(b.begin(), b.end());
    for (int i = 0; i < n; ++i)
        if (a[i] != b[i])
            p.push_back(i);
    if (p.size() == 2)
    {
        swap(a[p[0]], a[p[1]]);
        cout << (a == b);
        return 0;
    }
    long long ans = 0;
    if (p.empty())
    {
        for (int i = 0, j; i < n; i = j)
        {
            j = i + 1;
            while (j < n && a[i] == a[j])
                ++j;
            ans += 1LL * (j - i) * (j - i - 1) / 2;
        }
    }
    cout << ans;
}
