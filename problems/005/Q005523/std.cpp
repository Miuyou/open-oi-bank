#include <bits/stdc++.h>
using namespace std;
int n, k, d[26];
vector<int> v[26];
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    string a, b, ans;
    cin >> n >> k >> a;
    for (int i = 2; i <= n; ++i)
    {
        cin >> b;
        int j = 0;
        while (j < (int)min(a.size(), b.size()) && a[j] == b[j])
            ++j;
        if (j == (int)b.size() && a.size() > b.size())
        {
            puts("NO");
            return 0;
        }
        if (j < (int)min(a.size(), b.size()))
        {
            int x = a[j] - 'a', y = b[j] - 'a';
            v[x].push_back(y);
            d[y]++;
        }
        a.swap(b);
    }
    for (int i = 0; i < k; ++i)
        if (!d[i])
            q.push(i);
    while (!q.empty())
    {
        int x = q.top();
        q.pop();
        ans += char('a' + x);
        for (int y : v[x])
            if (!--d[y])
                q.push(y);
    }
    if ((int)ans.size() != k)
        puts("NO");
    else
        cout << ans;
}
