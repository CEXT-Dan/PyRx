import os
import tempfile
import traceback

from pypdf import PdfWriter

from pyrx import Ap, Ax


@Ap.Command()
def doit():
    # Keep track of generated profile paths to cleanly purge them upon completion
    silent_pc3_name = "DWG To PDF.pc3"

    try:
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        custom_configs = axDoc.plotConfigurations()
        try:
            custom_config = custom_configs.item("MyTempPDFConfig")
        except Exception:
            custom_config = custom_configs.add("MyTempPDFConfig")

        custom_config.setConfigName(silent_pc3_name)
        custom_config.setCanonicalMediaName("ANSI_full_bleed_B_(11.00_x_17.00_Inches)")
        custom_config.setPlotType(Ax.AcPlotType.acExtents)
        custom_config.setCenterPlot(True)
        custom_config.setUseStandardScale(True)
        custom_config.setStandardScale(Ax.AcPlotScale.acScaleToFit)
        custom_config.refreshPlotDeviceInfo()

        temp_files = []
        output_dir = r"E:\TEMP"
        axDoc.setVariable("BACKGROUNDPLOT", 0)

        plot = axDoc.plot()
        idx = 0

        for lay in axDoc.layouts():
            if lay.name() == "Model":
                continue
            lay.copyFrom(custom_config)
            axDoc.setActiveLayout(lay)
            temp_pdf_path = os.path.join(output_dir, f"temp_split_{idx}.pdf")
            temp_files.append(temp_pdf_path)
            plot.plotToFile(temp_pdf_path, custom_config)
            print(f"Plotted layout: {lay.name()}")
            idx += 1

        custom_config.clear()
        if not temp_files:
            print("No paper space layouts were found to plot.")
            return

        print("Merging PDFs into a single document...")
        merger = PdfWriter()
        for temp_file in temp_files:
            if os.path.exists(temp_file):
                merger.append(temp_file)
        final_output = os.path.join(output_dir, "CombinedOutputs.pdf")
        merger.write(final_output)
        merger.close()
        
        # Clean up temporary split PDFs
        for temp_file in temp_files:
            try:
                os.remove(temp_file)
            except OSError:
                pass
            
        print(f"Success! Combined PDF saved to {final_output}")

    except Exception as err:
        traceback.print_exc()
        print(f"Error : {err}")


# Manual-only AcadPlot exercise (no automated test for plotting).
# Run from AutoCAD with the `acadplot` command. Exercises every AcadPlot
# binding, including all three plotToFile / plotToDevice overloads.
# plotToDevice sends output to the physical printer, so it is off by
# default -- set _PLOT_TO_DEVICE to True only when that is wanted.
_PLOT_TO_DEVICE = False


@Ap.Command()
def acadplot():
    try:
        print(f"AcadPlot.className() = {Ax.AcadPlot.className()}")

        ax_app = Ap.Application.acadApplication()
        ax_doc = ax_app.activeDocument()
        plot = ax_doc.plot()

        saved_quiet_error_mode = plot.quietErrorMode()
        saved_number_of_copies = plot.numberOfCopies()
        saved_batch_plot_progress = plot.batchPlotProgress()
        try:
            print(f"quietErrorMode() = {saved_quiet_error_mode}")
            plot.setQuietErrorMode(True)
            print(f"after setQuietErrorMode(True): quietErrorMode() = {plot.quietErrorMode()}")

            print(f"numberOfCopies() = {saved_number_of_copies}")
            plot.setNumberOfCopies(1)
            print(f"after setNumberOfCopies(1): numberOfCopies() = {plot.numberOfCopies()}")

            print(f"batchPlotProgress() = {saved_batch_plot_progress}")
            plot.setBatchPlotProgress(True)
            print(
                "after setBatchPlotProgress(True): "
                f"batchPlotProgress() = {plot.batchPlotProgress()}"
            )

            # May display a plot preview -- dismiss it to continue.
            plot.setDisplayPlotPreview(Ax.AcPreviewMode.acPartialPreview)
            print("setDisplayPlotPreview(acPartialPreview) called")

            layout_names = [
                lay.name() for lay in ax_doc.layouts() if lay.name() != "Model"
            ]
            print(f"paper-space layouts: {layout_names}")
            if not layout_names:
                print("No paper space layouts; skipping plotToFile/plotToDevice.")
                return
            plot.setLayoutsToPlot(layout_names)
            print("setLayoutsToPlot() called")

            # entryCount is the number of entries expected in the batch;
            # there is no EndBatchMode binding, so keep this in this
            # manual command only, not in doit().
            ax_doc.setVariable("BACKGROUNDPLOT", 0)
            first_layout = next(
                lay for lay in ax_doc.layouts() if lay.name() == layout_names[0]
            )
            config_name = first_layout.configName()
            print(f"using layout {layout_names[0]!r} (configName={config_name!r})")

            output_dir = tempfile.gettempdir()
            plot.startBatchMode(3)
            print("plotToFile(filepath) ->", plot.plotToFile(os.path.join(output_dir, "acadplot_1.pdf")))
            print(
                "plotToFile(filepath, config) ->",
                plot.plotToFile(os.path.join(output_dir, "acadplot_2.pdf"), first_layout),
            )
            print(
                "plotToFile(filepath, config_name) ->",
                plot.plotToFile(os.path.join(output_dir, "acadplot_3.pdf"), config_name),
            )

            if _PLOT_TO_DEVICE:
                print("plotToDevice() ->", plot.plotToDevice())
                print("plotToDevice(config) ->", plot.plotToDevice(first_layout))
                print("plotToDevice(config_name) ->", plot.plotToDevice(config_name))
            else:
                print("Skipping plotToDevice() overloads (_PLOT_TO_DEVICE is False).")
        finally:
            plot.setQuietErrorMode(saved_quiet_error_mode)
            plot.setNumberOfCopies(saved_number_of_copies)
            plot.setBatchPlotProgress(saved_batch_plot_progress)
            print("restored quietErrorMode/numberOfCopies/batchPlotProgress")

    except Exception as err:
        traceback.print_exc()
        print(f"Error : {err}")