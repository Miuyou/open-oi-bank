#include <bits/stdc++.h>
using namespace std;
int d[200005], ans[2][200005];

void build(int n, int strict)
{
    vector<int> st;
    for (int i = n; i >= 1; --i)
    {
        while (!st.empty())
        {
            int x = d[st.back()];
            if (x < d[i] || (!strict && x == d[i]))
                break;
            st.pop_back();
        }
        if (!st.empty())
            ans[strict][i] = st.back();
        st.push_back(i);
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    build(n, 0);
    build(n, 1);
    while (q--)
    {
        string c;
        int i;
        cin >> c >> i;
        if (c == "step")
            cout << (i < n ? i + 1 : 0) << '\n';
        else
            cout << ans[c == "finish"][i] << '\n';
    }
}
