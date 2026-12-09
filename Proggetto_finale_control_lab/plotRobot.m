function plotRobot(x, y, theta, lineLength, StartX, StartY, StartTheta)
persistent hFig hPos hHead hTrail trailX trailY

if isempty(hFig) || ~ishandle(hFig)
    hFig = figure('name','Map of the Robot');
    hold on
    grid on
    axis equal
    xlim([0 100])
    ylim([0 100])
    xlabel('x'); ylabel('y')

    trailX = StartX;
    trailY = StartY;
    hTrail = plot(trailX, trailY, '-', 'Color', [0.6 0.6 0.6]);
    hPos   = plot(StartX, StartY, 'bo');
    hHead  = plot([StartX StartX+lineLength*cosd(StartTheta)], ...
                  [StartY StartY+lineLength*sind(StartTheta)], 'b');
    hold off
end

trailX(end+1) = x;
trailY(end+1) = y;
set(hTrail, 'xdata', trailX, 'ydata', trailY)
set(hPos,   'xdata', x,      'ydata', y)
set(hHead,  'xdata', [x x+lineLength*cosd(theta)], ...
            'ydata', [y y+lineLength*sind(theta)])
drawnow('limitrate')
end