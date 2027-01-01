#include <bits/stdc++.h>
using namespace std;
long long total;

int small(const vector<int> &a, int start, int len, int k)
{
    int b[5];
    for (int i = 0; i < len; ++i)
    {
        int j = i;
        while (j > 0 && b[j - 1] > a[start + i])
        {
            b[j] = b[j - 1];
            --j;
        }
        b[j] = a[start + i];
    }
    return b[k - 1];
}

int selectK(const vector<int> &a, int k)
{
    int n = (int)a.size();
    if (n <= 5)
        return small(a, 0, n, k);
    int g = (n + 4) / 5, h = (g + 1) / 2;
    vector<int> med(g);
    for (int i = 0; i < g; ++i)
    {
        int len = min(5, n - 5 * i);
        med[i] = small(a, 5 * i, len, (len + 1) / 2);
    }
    int p = selectK(med, h);
    vector<int> left, right;
    left.reserve(n);
    right.reserve(n);
    int e = 0;
    for (int x : a)
    {
        if (x < p)
            left.push_back(x);
        else if (x == p)
            ++e;
        else
            right.push_back(x);
    }
    int l = (int)left.size(), r = (int)right.size();
    int t = n - 5 * (g - 1);
    int limit = n - 3 * (h - 1) - (t + 1) / 2;
    cout << p << " " << l << " " << e << " " << r << " " << limit << "\n";
    total += n;
    if (k <= l)
        return selectK(left, k);
    if (k <= l + e)
        return p;
    return selectK(right, k - l - e);
}

int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;
    int ans = selectK(a, k);
    cout << ans << " " << total << "\n";
}
