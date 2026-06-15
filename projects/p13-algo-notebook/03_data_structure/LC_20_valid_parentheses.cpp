/*
 * LeetCode 20 有效的括号
 * 难度: ★★☆☆☆ | 标签: 栈
 *
 * 【题目】
 * 给定只含 (){}[] 的字符串，判断括号是否有效配对。
 * 有效: ()[]{} / {()}   无效: (] / ([)]
 *
 * 【思路】
 * 遍历每个字符：
 * - 左括号 ( [ { → 压入栈
 * - 右括号 ) ] } → 栈顶必须是匹配的左括号，否则无效
 * 最后栈必须为空。
 *
 * 匹配技巧：用 ASCII 距离判断
 * '('=40, ')'=41 → 差 1
 * '['=91, ']'=93 → 差 2
 * '{'=123, '}'=125 → 差 2
 * 不够统一，直接用 map 映射或用 if 判断更清晰。
 *
 * 【复杂度】O(n) 时间, O(n) 空间
 * 【面试追问】如果括号类型更多（如 <> 等），怎么扩展？→ 用 map 存配对。
 */

#include <string>
#include <stack>
using namespace std;

bool isValid(string s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);                       // 左括号入栈
        } else {
            if (st.empty()) return false;     // 右括号多了
            char top = st.top();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{'))
                return false;                  // 不匹配
            st.pop();
        }
    }
    return st.empty();                         // 栈空 = 全部匹配
}
