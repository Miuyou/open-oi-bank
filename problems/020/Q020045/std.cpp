#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Run
{
    ll x, d, k;
};
struct Record
{
    char tag;
    union
    {
        ll point;
        Run seg;
    };
    void read()
    {
        cin >> tag;
        if (tag == 'P')
        {
            ll x;
            cin >> x;
            point = x;
        }
        else
        {
            ll x, d, k;
            cin >> x >> d >> k;
            seg.x = x;
            seg.d = d;
            seg.k = k;
        }
    }
    ll first() const
    {
        return tag == 'P' ? point : seg.x;
    }
    ll size() const
    {
        return tag == 'P' ? 1 : seg.k;
    }
    ll last() const
    {
        return tag == 'P' ? point : seg.x + (seg.k - 1) * seg.d;
    }
    bool append(const Record &b)
    {
        ll d = b.first() - last();
        if (tag == 'R' && seg.d != d)
            return false;
        if (b.tag == 'R' && b.seg.d != d)
            return false;
        ll x = first(), k = size() + b.size();
        tag = 'R';
        seg.x = x;
        seg.d = d;
        seg.k = k;
        return true;
    }
};
int main()
{
    int n;
    cin >> n;
    Record a;
    a.read();
    vector<int> ans;
    for (int i = 2; i <= n; ++i)
    {
        Record b;
        b.read();
        if (!a.append(b))
        {
            ans.push_back(i - 1);
            a = b;
        }
    }
    ans.push_back(n);
    cout << ans.size() << "\n";
    for (int i : ans)
        cout << i << " ";
}
