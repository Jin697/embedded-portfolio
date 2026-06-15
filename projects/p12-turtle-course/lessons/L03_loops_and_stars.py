"""L3: 循环的力量 — 画12角星形"""
import turtle

t = turtle.Turtle()
t.speed(0)
t.pencolor("#FF6B6B")
t.pensize(2)

# 关键理解: for 循环让代码执行 12 次, 不用写 12 遍 forward+right
for i in range(12):
    t.forward(150)
    t.right(150)  # 150° = 画星形的角度

# 扩展: 改变循环次数会得到不同形状！
# range(5) + right(144) = 五角星
# range(8) + right(135) = 八角星

t.hideturtle()
turtle.done()
