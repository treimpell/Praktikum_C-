import atexit

import matplotlib.pyplot as plt
import numpy as np
import sys

argv = sys.argv

atexit.register(plt.close, 'all')

filename = argv[1] if len(argv) > 1 else 'data.csv'
# print (argv)

saving = False

if len(argv) > 2 and argv[2] == '--save':
    saving = True

def plot_data(lines):
    metadata = lines[0].strip().split(',')
    # print(f"Metadata: {metadata}")
    isDashed = False
    function_plot = False
    scatter_plot = False
    curve_plot = False
    if "dashed" in metadata:
        isDashed = True
    if "function_plot" in metadata:
        function_plot = True
    if "scatter_plot" in metadata:
        scatter_plot = True
    if "curve_plot" in metadata:
        curve_plot = True
    name = "Data"
    for item in metadata:
        if item.startswith("name:"):
            name = item.split(':')[1].strip()
    data = lines[1:]
    x = []
    x_errs = []
    y = []
    y_errs = []
    for row in data:
        # print(f"Row: {row}")
        row = row.split(' ')
        x.append(float(row[0]))
        x_errs.append(float(row[1]))
        y.append(float(row[2]))
        y_errs.append(float(row[3]))
    if scatter_plot:
        plt.errorbar(x, y, xerr=x_errs, yerr=y_errs, fmt='o', label=name, capsize=3)
    elif function_plot:
        if isDashed:
            plt.plot(x, y, 'r--', label=name)
        else:
            plt.plot(x, y, 'b-', label=name)
    elif curve_plot:
        if isDashed:
            plt.plot(x, y, 'r--', label=name)
        else:
            plt.plot(x, y, 'b-', label=name)
    handles, labels = plt.gca().get_legend_handles_labels()
    if handles:
        plt.legend()
    plt.grid()
    
def seperate_plots(filename):
    plt.figure()
    with open(filename, 'r') as f:
        lines = f.readlines()
    metadata = lines[0].strip().split(',')
    
    title = [item.split(':')[1].strip() for item in metadata if item.startswith('Figure:')]
    plt.title(title[0] if title else 'Plot from CSV Data')
    x_label = [item.split(':')[1].strip() for item in metadata if item.startswith('XLabel:')]
    y_label = [item.split(':')[1].strip() for item in metadata if item.startswith('YLabel:')]
    # print(f"Title: {title}, X Label: {x_label}, Y Label: {y_label}")
    plt.xlabel(x_label[0] if x_label else 'X-axis')
    plt.ylabel(y_label[0] if y_label else 'Y-axis')
    
    lines = lines[1:]  # Skip the metadata line
    div_indx = [i for i, line in enumerate(lines) if line.strip() == '---']
    # print(f"Division indices: {div_indx}")
    while div_indx:
        i = div_indx[0]
        # print(lines[:i])
        # print(i)
        plot_data(lines[:i])
        lines = lines[i+1:]
        div_indx = [i for i, line in enumerate(lines) if line.strip() == '---']
        # print("New lines: ", lines)
    if saving:
        plt.savefig(filename.replace("." + filename.split(".")[-1], '.png'))
    else:
        plt.show()

seperate_plots(filename)