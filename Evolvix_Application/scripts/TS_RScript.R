#!/usr/bin/Rscript
#THIS IS THE LATEST WORKING VERSION
require(reshape2)
require(ggplot2)

cat("\nSetting directories and Timestamp..\n")
#set directories and Timestamp
Directory <- paste(commandArgs(TRUE)[1], "Results_Most_Recent", sep="/")
#Directory <- paste("/Users/iratxo/Evolvix/Evolvix_Application", "Results_Most_Recent", sep="/")
PDF_Directory <- paste(Directory, "/", "PDFs", sep="")
TS_Directory  <- paste(Directory, "/", "Raw_Time_Series", sep="")
cat("Gathering the Time Series files..\n")

#gather the Time Series files
TS.Files <- list.files(TS_Directory, 
                       pattern="\\.txt$", full=TRUE)
TS.MData <- melt(lapply( TS.Files, function(x)read.table(x, header= TRUE)), id.vars = "Time")

cat("Renaming the Columns..\n")
#rename the Columns
names(TS.MData)[names(TS.MData)=="V1"] <- "Time"
names(TS.MData)[names(TS.MData)=="L1"] <- "TS_ID"
names(TS.MData)[names(TS.MData)=="variable"] <- "Part"
names(TS.MData)[names(TS.MData)=="value"] <- "Count"

cat("Setting the output Filenames..\n")
#set the output Filenames
TS.MData$TS_ID <- TS.MData$TS_ID-1
TimeSeries_ID <- unique(TS.MData$TS_ID)
TS.OutputFileNames <- paste(PDF_Directory, "/", "TSC_",
                            levels(TS.MData$Part), "_TS_ID-",
                            TimeSeries_ID, ".pdf", sep="") # Part Names

cat("Obtaining the Time and Count Limits for Fixed Plotting..\n")
#obtain the Time and Count Limits for Fixed Plotting
Time_lim <- c(min(TS.MData$Time), max(TS.MData$Time))
Count_lim <- c(min(TS.MData$Count), max(TS.MData$Count))

cat("Plotting the Full graph with all the requested Parts..\n")
#plot the Full graph with all the requested Parts
TS.Full <- ggplot(TS.MData, aes(Time, Count)) + 
  geom_line(aes(colour = Part)) + 
  theme_bw() +
  scale_x_continuous("Time", limits= Time_lim) + 
  scale_y_continuous("Count", limits= Count_lim) +
  #theme(legend.position = "none") +
  labs(title = paste("Timeseries Overview", "    "))

#open PDF file
pdf(file = paste(PDF_Directory, "/", "TSC_Overview", ".pdf", sep=""))
print(TS.Full)
cat("Plotting the Single graphs..\n")
#Plot the Single Graphs with fixed and unfixed axis, in the Overview pdf for the former and in separate files for the latter
for(i in 1:length(TS.OutputFileNames)) {
 j=i-1;
  TS.SingleData <- subset(TS.MData, TS.MData$TS_ID==j)
  
  TS.SinglePlot <- ggplot(TS.SingleData, aes(Time, Count)) + 
   geom_line(aes(color = Part)) + 
   geom_point() +
    theme_bw() +
    scale_x_continuous("Time", limits= Time_lim) + 
    scale_y_continuous("Count", limits= Count_lim) +
    theme(legend.position = "none") +
    labs(title = paste(as.character(TS.SingleData$Part[1]), "    "))
  
  print(TS.SinglePlot)
  
  TS.SinglePlot <- ggplot(TS.SingleData, aes(Time, Count)) + 
    geom_line(aes(color = Part)) + 
    geom_point() + 
    theme_bw() +
    scale_x_continuous("Time") + 
    scale_y_continuous("Count") +
    theme(legend.position = "none") +
    labs(title = paste(as.character(TS.SingleData$Part[1]), "    "))
  
  suppressMessages(ggsave(TS.OutputFileNames[i], TS.SinglePlot))
}
cat("\nDone\n")
graphics.off()



