from django.shortcuts import render

# Create your views here.

tasks = ["clean", "cook", "iron"]

def index(request):
    return render(request, "tasks/index.html", {
        "tasks": tasks
    })

def add(request):
    return render(request, "tasks/add.html")
