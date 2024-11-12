% Motor plots only

% Determine whether some of the data has come in poorly. This will be
% indicated by whole portions of rows with 255 in them due to
% communications errors.
badCommandLeft = find(all(rt_DrivetrainLeft(:,1:8) == 255,2));
badFeedbackLeft = find(all(rt_DrivetrainLeft(:,11:18) == 255,2));
badCommandRight = find(sum(rt_DrivetrainRight(:,1:8) == 255,2) > 5);
badFeedbackRight = find(sum(rt_DrivetrainRight(:,11:18) == 255,2) > 5);

% Universal Command (setting "bad" values to NaN so they don't plot)
% Left
opStateMotorL = uint8todouble(0,0,rt_DrivetrainLeft(:,1),rt_DrivetrainLeft(:,2));
opStateMotorL(badCommandLeft) = nan;
reqMotorTorqueL = (0.1*uint8todouble(0,0,rt_DrivetrainLeft(:,3),rt_DrivetrainLeft(:,4))) - 3212.8;
reqMotorTorqueL(badCommandLeft) = nan;
limMotorSpeedFL = (0.5*uint8todouble(0,0,rt_DrivetrainLeft(:,5),rt_DrivetrainLeft(:,6))) - 16064;
limMotorSpeedFL(badCommandLeft) = nan;
limMotorSpeedRL = (0.5*uint8todouble(0,0,rt_DrivetrainLeft(:,7),rt_DrivetrainLeft(:,8))) - 16064;
limMotorSpeedRL(badCommandLeft) = nan;
% Right
opStateMotorR = uint8todouble(0,0,rt_DrivetrainRight(:,1),rt_DrivetrainRight(:,2));
opStateMotorR(badCommandRight) = nan;
reqMotorTorqueR = (0.1*uint8todouble(0,0,rt_DrivetrainLeft(:,3),rt_DrivetrainLeft(:,4))) - 3212.8;
reqMotorTorqueR(badCommandRight) = nan;
limMotorSpeedFR = (0.5*uint8todouble(0,0,rt_DrivetrainRight(:,5),rt_DrivetrainRight(:,6))) - 16064;
limMotorSpeedFR(badCommandRight) = nan;
limMotorSpeedRR = (0.5*uint8todouble(0,0,rt_DrivetrainLeft(:,7),rt_DrivetrainLeft(:,8))) - 16064;
limMotorSpeedRR(badCommandRight) = nan;

% Accurate feedback message (setting "bad" values to NaN so they don't plot)
% Left
trueMotorTorqueL = (0.1*uint8todouble(0,0,rt_DrivetrainLeft(:,11),rt_DrivetrainLeft(:,12))) - 3212.8;
trueMotorTorqueL(badFeedbackLeft) = nan;
trueMotorVoltageL = (0.1*uint8todouble(0,0,rt_DrivetrainLeft(:,13),rt_DrivetrainLeft(:,14))) - 3212.8;
trueMotorVoltageL(badFeedbackLeft) = nan;
trueMotorCurrentL = (0.1*uint8todouble(0,0,rt_DrivetrainLeft(:,15),rt_DrivetrainLeft(:,16))) - 3212.8;
trueMotorCurrentL(badFeedbackLeft) = nan;
trueMotorSpeedL = (0.5*uint8todouble(0,0,rt_DrivetrainLeft(:,17),rt_DrivetrainLeft(:,18))) - 16064;
trueMotorSpeedL(badFeedbackLeft) = nan;
% RIGHT
trueMotorTorqueR = (0.1*uint8todouble(0,0,rt_DrivetrainRight(:,11),rt_DrivetrainRight(:,12))) - 3212.8;
trueMotortrueMotorTorqueRTorqueL(badFeedbackRight) = nan;
trueMotorVoltageR = (0.1*uint8todouble(0,0,rt_DrivetrainRight(:,13),rt_DrivetrainRight(:,14))) - 3212.8;
trueMotorVoltageR(badFeedbackRight) = nan;
trueMotorCurrentR = (0.1*uint8todouble(0,0,rt_DrivetrainRight(:,15),rt_DrivetrainRight(:,16))) - 3212.8;
trueMotorCurrentR(badFeedbackRight) = nan;
trueMotorSpeedR = (0.5*uint8todouble(0,0,rt_DrivetrainRight(:,17),rt_DrivetrainRight(:,18))) - 16064;
trueMotorSpeedR(badFeedbackRight) = nan;


%% Plots

% This addresses the left motor figure, if it exists. If not, it
% creates a new one.
if ~exist('handleMotorFig','var')
    handleMotorFig = figure('Name','Motors','NumberTitle','off');
else
    figure(handleMotorFig);
end

% Torque
subplot(2,2,1)
plot(rt_tout,trueMotorTorqueL,rt_tout,trueMotorTorqueR)
title('Accurate Feedback: Torque')
xlabel('Time (s)')
ylabel('Torque (Nm)')
legend('Left','Right')
[myMin,myMax] = plottingMinMax([trueMotorTorqueL; trueMotorTorqueR],0.1);
ylim([myMin,myMax])

% Voltage
subplot(2,2,2)
plot(rt_tout,trueMotorVoltageL,rt_tout,trueMotorVoltageR)
title('Accurate Feedback: Voltage')
xlabel('Time (s)')
ylabel('Voltage (V)')
legend('Left','Right')
[myMin,myMax] = plottingMinMax(trueMotorVoltageL,0.1);
ylim([myMin,myMax])

% Current
subplot(2,2,3)
plot(rt_tout,trueMotorCurrentL,rt_tout,trueMotorCurrentR)
title('Accurate Feedback: Current')
xlabel('Time (s)')
ylabel('Current (A)')
legend('Left','Right')
[myMin,myMax] = plottingMinMax(trueMotorCurrentL,0.1);
ylim([myMin,myMax])

% Speed
subplot(2,2,4)
plot(rt_tout,trueMotorSpeedL,rt_tout,trueMotorSpeedR)
title('Accurate Feedback: Speed')
xlabel('Time (s)')
ylabel('Speed (rpm)')
legend('Left','Right')
[myMin,myMax] = plottingMinMax(trueMotorSpeedL,0.1);
ylim([myMin,myMax])

% Function to determine a reasonable plotting interval for data, excerpting
% the outliers and giving a little inflation of the vertical axis above and
% below the actual data min and max
function [minVal,maxVal] = plottingMinMax(data,inflation)
    minVal = min(rmoutliers(data));
    maxVal = max(rmoutliers(data));
    % Inflate the window
    minVal = minVal - inflation*(maxVal-minVal);
    maxVal = maxVal + inflation*(maxVal-minVal);
end