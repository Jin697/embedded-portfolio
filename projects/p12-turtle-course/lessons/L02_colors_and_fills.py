"""L2: 颜色与填充 — 彩虹圆环"""
import turtle

t = turtle.Turtle()
t.speed(0)
t.pensize(2)

rainbow = ["#FF0000", "#FF7F00", "#FFFF00", "#00FF00",
           "#0000FF", "#4B0082", "#9400D3"]

for r in range(120, 20, -15):
    t.pencolor(rainbow[r % 7])
    t.circle(r)  # 画半径为 r 的圆
    t.penup()
    t.right(90); t.forward(15); t.left(90)
    t.pendown()

t.hideturtle()
turtle.done()
