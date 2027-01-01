#include <bits/stdc++.h>
using namespace std;
int edits(const vector<int> &extra, const vector<int> &need, int d)
{
    int ans = extra.size() + need.size();
    auto i = extra.begin(), j = need.begin();
    while (i != extra.end() && j != need.end())
    {
        if (*j < *i)
            ++j;
        else if (*j - *i > d)
            ++i;
        else
        {
            --ans;
            ++i;
            ++j;
        }
    }
    return ans;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n), b(m), extra, need;
    for (int &x : a)
        cin >> x;
    for (int &x : b)
        cin >> x;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(extra));
    set_difference(b.begin(), b.end(), a.begin(), a.end(), back_inserter(need));
    int l = 0, r = 1000000000;
    if (edits(extra, need, r) > k)
    {
        cout << -1 << "\n";
        return 0;
    }
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (edits(extra, need, mid) <= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << " " << edits(extra, need, l) << "\n";
}
