% Script to link all axes that are visible on screen
myAxes = findall(groot,'type','axes');
linkaxes(myAxes,'x')