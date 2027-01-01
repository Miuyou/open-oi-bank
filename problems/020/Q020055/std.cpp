#include <bits/stdc++.h>
using namespace std;
using ll = long long;
class Roster
{
    int n;
    vector<int> club, cnt;
    ll sum = 0;
    ll value(ll s) const
    {
        return s * (s - 1) / 2 * (n - s);
    }
    void change(int c, int d)
    {
        sum -= value(cnt[c]);
        cnt[c] += d;
        sum += value(cnt[c]);
    }

public:
    Roster(const vector<int> &a) : n((int)a.size() - 1), club(a), cnt(n + 1)
    {
        for (int i = 1; i <= n; ++i)
            ++cnt[club[i]];
        for (int c = 1; c <= n; ++c)
            sum += value(cnt[c]);
    }
    void transfer(int i, int c)
    {
        if (club[i] == c)
            return;
        change(club[i], -1);
        change(c, 1);
        club[i] = c;
    }
    ll answer() const
    {
        return sum;
    }
};
int main()
{
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    Roster book(a);
    while (q--)
    {
        int i, c;
        cin >> i >> c;
        book.transfer(i, c);
        cout << book.answer() << "\n";
    }
}
