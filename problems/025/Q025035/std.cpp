#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
string s[N];
vector<int> add[N], bucket[10], ord;
long long ans[N];
int main()
{
    int n, len = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        int m = s[i].size();
        len = max(len, m);
        add[m].push_back(i);
    }
    for (int j = len; j >= 1; --j)
    {
        for (int i : add[j])
            bucket[s[i][j - 1] - '0'].push_back(i);
        for (int i : ord)
            bucket[s[i][j - 1] - '0'].push_back(i);
        ord.clear();
        for (int c = 0; c < 10; ++c)
        {
            for (int i : bucket[c])
            {
                ord.push_back(i);
                ans[j] += 1LL * (int)ord.size() * i;
            }
            bucket[c].clear();
        }
    }
    for (int i = 1; i <= len; ++i)
        cout << ans[i] << (i == len ? '\n' : ' ');
}
