#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Record
{
    int cnt, prev, last;
};
map<string, Record> a;
int loss[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j + k <= int(s.size()); ++j)
        {
            Record &r = a[s.substr(j, k)];
            if (r.last == i)
                continue;
            ++r.cnt;
            r.prev = r.last;
            r.last = i;
        }
    }
    int tot = 0;
    for (auto &item : a)
    {
        auto r = item.second;
        if (r.cnt >= 2)
            ++tot;
        if (r.cnt == 2)
        {
            ++loss[r.prev];
            ++loss[r.last];
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << tot - loss[i] << (i == n ? '\n' : ' ');
}
