"""Glance Screensaver: the ESPHome side. This file stays this short: smart_display.register_plugin() reads the id, the version,
the screensavers and the screen's texts from the manifest and translations/ beside this folder
(docs/FIRMWARE_API.md of tessera-plugins)."""
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import smart_display
from esphome.const import CONF_ID

# The core component every Tessera screen has; the plugin API lives in it.
DEPENDENCIES = ["smart_display"]

veille_ns = cg.esphome_ns.namespace("glance_screensaver")
Veille = veille_ns.class_("Veille", cg.Component)

CONFIG_SCHEMA = cv.Schema({cv.GenerateID(): cv.declare_id(Veille)}).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
