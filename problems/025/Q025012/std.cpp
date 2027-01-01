#include <bits/stdc++.h>
using namespace std;
const int P = 1000000007;
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n), b(m), c(k), lo, sum, hi, d;
    for (int &x : a)
        cin >> x;
    for (int &x : b)
        cin >> x;
    for (int &x : c)
        cin >> x;
    set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(lo));
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(sum));
    set_intersection(sum.begin(), sum.end(), c.begin(), c.end(), back_inserter(hi));
    if (!includes(hi.begin(), hi.end(), lo.begin(), lo.end()))
    {
        cout << 0;
        return 0;
    }
    set_difference(hi.begin(), hi.end(), lo.begin(), lo.end(), back_inserter(d));
    long long ans = 1;
    for (int i = 0, j; i < (int)d.size(); i = j)
    {
        j = i + 1;
        while (j < (int)d.size() && d[j] == d[i])
            ++j;
        ans = ans * (j - i + 1) % P;
    }
    cout << ans;
}
