"""L1: 初识 Turtle — 画出你的第一个彩色正方形"""
import turtle

t = turtle.Turtle()
t.speed(3)
t.pensize(3)

colors = ["red", "blue", "green", "purple"]
for c in colors:
    t.pencolor(c)
    t.forward(100)  # 前进 100 像素
    t.right(90)     # 右转 90 度

t.hideturtle()
turtle.done()
