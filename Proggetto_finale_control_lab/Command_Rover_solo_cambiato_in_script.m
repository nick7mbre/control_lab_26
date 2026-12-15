%Make the rover follow path instructions from MATLAB
%This script shows how we can use the localization algorithm to check for rover's progress and provide appropriate path instructions to the rover from MATLAB. 

%Step 1: Prepare the MATLAB Workspace 
%Before we start anything, let's clear the command window, clear any previous images, close any open figures and load the calibration data.
clear;
close all;
clc;
load color.mat;
load orthoCalibrationData.mat;
load offsetCalibrationRover.mat;

%Step 2: Enter the arena's dimensions and calculate conversion factor
%Let's also ensure that we calculate a conversion factor from pixels to cms (this will be used later) and set the arena dimensions.
% Arena dimensions in centimeters
arenaHeight= 50;
arenaWidth = 70;

% Calculate the conversion factor to change between pixels and centimeters
arenaWidthPx = max(newCorners(:,1)) - min(newCorners(:,1));
arenaHeightPx = max(newCorners(:,2)) - min(newCorners(:,2));
cmsPerPxHeight = arenaHeight/arenaHeightPx;
cmsPerPxWidth = arenaWidth/arenaWidthPx;

% Package the scaling factors into a vector
cmsPerPx = [cmsPerPxWidth, cmsPerPxHeight];

%Step 3: Initialize the webcam
%Now let's initialize the webcam. Use the Automatic suggestion to enter your webcam in cam variable.
% Initialize the webcam
cam = webcam('Iriun Webcam');
preview(cam);
response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
if ~strcmpi(response,'yes')
    while ~strcmpi(response,'yes')
        response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
        clc;
    end
end
closePreview(cam);

%Step 4: Get the location of the Rover
%Once the camera feed has been established, we will use the rover's calibration data to determine the location of the rover within the image. Please ensure that the rover and target are located in different areas within the arena before running this section.
% Take a snapshot
im = snapshot(cam);

% Translate the image to the orthogonal view (Top View)
orthoViewRover = im2orthoview(im,tform,outputView, outputSize);

% Determine the coordinates for the center of the colored disk without corrections
% and the rover's heading (its orientation)
[discCenterX, discCenterY, heading] = roverPosAng(orthoViewRover,P);

% Determine the coordinates of the rover's center while incorporating offset values in cm's
[cmRoverInitial(1), cmRoverInitial(2)] = getLocation(discCenterX, discCenterY, newCorners,...
    horzOffsetRange, verticalOffsetRange, arenaHeight, cmsPerPx);

desiredY = cmRoverInitial(2)+30;

%Step 5: Create objects to connect to the IP ports on the rover
%Enter your rover's IP address here. When you download the code to the rover, it will show the IP address of the rover. 
t = tcpclient('10.41.156.146',25000);
%t.ByteOrder = 'littleEndian';
t1 = tcpclient('10.41.156.146',25001);
%t1.ByteOrder = 'littleEndian';

%Step 6: Move forward and drop the forklift
moveFlag = 1;
while moveFlag
    fopen(t);
    for count = 1:20
        % This loop runs for approximately 1 second
        fwrite(t,moveFlag,'double');
    end
    fclose(t);
    % Take a snapshot
    im = snapshot(cam);
    
    % Translate the image to the orthogonal view (Top View)
    orthoViewRover = im2orthoview(im,tform,outputView, outputSize);
    
    % Determine the coordinates for the center of the colored disk without corrections
    % and the rover's heading (its orientation)
    [discCenterX, discCenterY, headingCurrent] = roverPosAng(orthoViewRover,P);
    
    [cmRoverCurrent(1), cmRoverCurrent(2)] = getLocation(discCenterX, discCenterY, newCorners,...
        horzOffsetRange, verticalOffsetRange, arenaHeight, cmsPerPx);
    
    displayText = ['Current Y location of rover is ' num2str(cmRoverCurrent(2))];
    disp(displayText)
    
    if abs(desiredY - cmRoverCurrent(2)) < 5  
        % Code to drop the forklift
        fopen(t1);
        for angle = 180:-1:0
            fwrite(t1,angle,'double');
        end
        fclose(t1);
        moveFlag = 0;
    else
        % Do nothing
    end
end
%Copyright 2018 - 2020 The MathWorks, Inc.
