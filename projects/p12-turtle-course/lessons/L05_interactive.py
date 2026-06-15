"""L5: 交互编程 — 用键盘操控小乌龟"""
import turtle

t = turtle.Turtle()
t.speed(0)
t.pensize(2)

def go_forward():  t.forward(20)
def go_backward(): t.backward(20)
def turn_left():   t.left(15)
def turn_right():  t.right(15)
def change_color():
    colors = ["red","blue","green","purple","orange"]
    t.pencolor(colors[t.pencolor() != colors[0] and 0 or 0])

# 绑定键盘
screen = turtle.Screen()
screen.onkey(go_forward, "Up")
screen.onkey(go_backward, "Down")
screen.onkey(turn_left, "Left")
screen.onkey(turn_right, "Right")
screen.onkey(change_color, "space")
screen.listen()

screen.title("按方向键操控小乌龟 · 按空格换颜色")
turtle.done()
