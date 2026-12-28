/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author            Notes
 * 2021-02-25     iysheng           first version
 * 2022-05-03     BruceOu           optimization adc
 * 2026-12-08     RT-Thread         pin init moved to board
 */

#include "drv_adc.h"

#define DBG_TAG             "drv.adc"
#define DBG_LVL             DBG_INFO

#include <rtdbg.h>

#ifdef RT_USING_ADC

#if defined(BSP_USING_ADC0)
struct rt_adc_device adc0;
#endif

#if defined(BSP_USING_ADC1)
struct rt_adc_device adc1;
#endif

#if defined(BSP_USING_ADC2)
struct rt_adc_device adc2;
#endif

#define MAX_EXTERN_ADC_CHANNEL     GD32_ADC_CHANNEL_COUNT

#ifndef ADC_ROUTINE_CHANNEL
#define ADC_ROUTINE_CHANNEL ADC_REGULAR_CHANNEL
#endif
#ifndef ADC_FLAG_EORC
#define ADC_FLAG_EORC ADC_FLAG_EOC
#endif


static const struct gd32_adc adc_obj[] = {
#ifdef BSP_USING_ADC0
    {
        #if defined SOC_SERIES_GD32E23x
        ADC,
        RCU_ADC,
        #else
        ADC0,
        RCU_ADC0,
        #endif
        &adc0,
        "adc0",
    },
#endif

#ifdef BSP_USING_ADC1
    {
        ADC1,
        RCU_ADC1,
        &adc1,
        "adc1",
    },
#endif
#ifdef BSP_USING_ADC2
    {
        ADC2,
        RCU_ADC2,
        &adc2,
        "adc2",
    },
#endif
};

#warning "gd32_adc_gpio_init should be defined in board_msd_init.c"
rt_weak rt_err_t gd32_adc_gpio_init(rt_uint32_t adc_periph, rt_int8_t channel)
{
    RT_UNUSED(adc_periph);
    RT_UNUSED(channel);

    LOG_E("board-level gd32_adc_gpio_init() is not implemented");
    return -RT_ENOSYS;
}

/**
* @brief ADC clock Initialization
*        This function enables and configures the ADC clock.
* @param device
* @retval None
*/
static void gd32_adc_clk_init(struct rt_adc_device *device)
{
    struct gd32_adc *adc = (struct gd32_adc *)device->parent.user_data;

    /* enable ADC clock */
    rcu_periph_clock_enable(adc->adc_clk);

#if defined SOC_SERIES_GD32H7xx || defined SOC_SERIES_GD32H77x_H78X
    uint32_t adc_periph = (uint32_t)(adc->adc_periph);

    if (adc->adc_clk == RCU_ADC1)
    {
        rcu_periph_clock_enable(RCU_ADC0);
        adc_deinit(adc_periph);
        adc_clock_config(ADC0, ADC_CLK_SYNC_HCLK_DIV6);
    }
    else
    {
        adc_deinit(adc_periph);
        adc_clock_config(adc_periph, ADC_CLK_SYNC_HCLK_DIV6);
    }
#endif
}

/**
* @brief ADC enable
*        This function enable adc.
* @param device, channel, enabled
* @retval None
*/
static rt_err_t gd32_adc_enabled(struct rt_adc_device *device, rt_int8_t channel, rt_bool_t enabled)
{
    uint32_t adc_periph;
    rt_err_t ret;
    struct gd32_adc *adc = (struct gd32_adc *)device->parent.user_data;

    if ((channel < 0) || (channel >= MAX_EXTERN_ADC_CHANNEL))
    {
        LOG_E("invalid channel");
        return -RT_EINVAL;
    }

    adc_periph = (uint32_t)(adc->adc_periph);

    if (enabled == ENABLE)
    {
        gd32_adc_clk_init(device);

        ret = gd32_adc_gpio_init(adc_periph, channel);
        if (ret != RT_EOK)
        {
            LOG_E("%s channel %d pin init failed", adc->device_name, channel);
            return ret;
        }

        #if defined SOC_SERIES_GD32E23x
        adc_data_alignment_config(ADC_DATAALIGN_RIGHT);
        #else
        adc_data_alignment_config(adc_periph, ADC_DATAALIGN_RIGHT);
        #endif

        #if defined SOC_SERIES_GD32F4xx || defined SOC_SERIES_GD32F5xx
        adc_channel_length_config(adc_periph, ADC_ROUTINE_CHANNEL, 1);
        adc_external_trigger_source_config(adc_periph, ADC_ROUTINE_CHANNEL, ADC_EXTTRIG_ROUTINE_EXTI_11);
        adc_external_trigger_config(adc_periph, ADC_ROUTINE_CHANNEL, ENABLE);
        #elif defined SOC_SERIES_GD32E23x
        adc_channel_length_config(ADC_ROUTINE_CHANNEL, 1);
        adc_external_trigger_source_config(ADC_ROUTINE_CHANNEL, ADC_EXTTRIG_REGULAR_NONE);
        adc_external_trigger_config(ADC_ROUTINE_CHANNEL, ENABLE);
        #elif defined SOC_SERIES_GD32H7xx || defined SOC_SERIES_GD32H77x_H78X
        adc_channel_length_config(adc_periph, ADC_ROUTINE_CHANNEL, 1);
        adc_external_trigger_config(adc_periph, ADC_ROUTINE_CHANNEL, EXTERNAL_TRIGGER_DISABLE);
        #else
        adc_channel_length_config(adc_periph, ADC_ROUTINE_CHANNEL, 1);
        adc_external_trigger_source_config(adc_periph, ADC_ROUTINE_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
        adc_external_trigger_config(adc_periph, ADC_ROUTINE_CHANNEL, ENABLE);
        #endif

        #if defined SOC_SERIES_GD32E23x
        adc_enable();
        #else
        adc_enable(adc_periph);
        #endif
        rt_thread_mdelay(1);

        /* ADC calibration and reset calibration */
        #if defined SOC_SERIES_GD32E23x
        adc_calibration_enable();
        #else
        adc_calibration_enable(adc_periph);
        #endif
    }
    else
    {
        #if defined SOC_SERIES_GD32E23x
        adc_disable();
        #else
        adc_disable(adc_periph);
        #endif
    }
    return RT_EOK;
}

/**
* @brief convert adc.
*        This function get adc value.
* @param device, channel, value
* @retval None
*/
static rt_err_t gd32_adc_convert(struct rt_adc_device *device, rt_int8_t channel, rt_uint32_t *value)
{
    uint32_t adc_periph;
    uint32_t timeout = 0;
    struct gd32_adc *adc = (struct gd32_adc *)(device->parent.user_data);

    if (!value)
    {
        LOG_E("invalid param");
        return -RT_EINVAL;
    }

    adc_periph = (uint32_t)(adc->adc_periph);

    if ((channel < 0) || (channel >= MAX_EXTERN_ADC_CHANNEL))
    {
        LOG_E("invalid channel");
        return -RT_EINVAL;
    }

    #if defined SOC_SERIES_GD32E23x
    adc_flag_clear(ADC_FLAG_EOC | ADC_FLAG_STRC);
    #else
    adc_flag_clear(adc_periph, ADC_FLAG_EORC | ADC_FLAG_STRC);
    #endif
#if defined SOC_SERIES_GD32F4xx || defined SOC_SERIES_GD32F5xx
    adc_routine_channel_config(adc_periph, 0, channel, ADC_SAMPLETIME_480);
    adc_software_trigger_enable(adc_periph, ADC_ROUTINE_CHANNEL);
#elif defined SOC_SERIES_GD32H7xx
    adc_regular_channel_config(adc_periph, 0, channel, 24);
    adc_software_trigger_enable(adc_periph, ADC_ROUTINE_CHANNEL);
#elif defined SOC_SERIES_GD32H77x_H78X
    adc_routine_channel_config(adc_periph, 0, channel, 24);
    adc_software_trigger_enable(adc_periph, ADC_ROUTINE_CHANNEL);
#elif defined SOC_SERIES_GD32E23x
    adc_regular_channel_config(0, channel, ADC_SAMPLETIME_13POINT5);
    adc_software_trigger_enable(ADC_ROUTINE_CHANNEL);
#else
    adc_regular_channel_config(adc_periph, 0, channel, ADC_SAMPLETIME_13POINT5);
    adc_software_trigger_enable(adc_periph, ADC_ROUTINE_CHANNEL);
#endif

    #if defined SOC_SERIES_GD32E23x
    while (!adc_flag_get(ADC_FLAG_EOC))
    #else
    while (!adc_flag_get(adc_periph, ADC_FLAG_EORC))
    #endif
    {
        if(timeout >= 100)
        {
            #if defined SOC_SERIES_GD32E23x
            adc_flag_clear(ADC_FLAG_EOC | ADC_FLAG_STRC);
            #else
            adc_flag_clear(adc_periph, ADC_FLAG_EORC | ADC_FLAG_STRC);
            #endif
            LOG_E("Convert Timeout");
            return -RT_ETIMEOUT;
        }
        else
        {
            timeout++;
            rt_thread_mdelay(1);
        }
    }

#if defined SOC_SERIES_GD32F4xx
    *value = adc_routine_data_read(adc_periph);
    adc_flag_clear(adc_periph, ADC_FLAG_EOC | ADC_FLAG_STRC);
#elif defined SOC_SERIES_GD32E23x
    *value = adc_regular_data_read();
    adc_flag_clear(ADC_FLAG_EOC | ADC_FLAG_STRC);
#elif defined SOC_SERIES_GD32H77x_H78X
    *value = adc_routine_data_read(adc_periph);
    adc_flag_clear(adc_periph, ADC_FLAG_EORC | ADC_FLAG_STRC);
#else
    *value = adc_regular_data_read(adc_periph);
    adc_flag_clear(adc_periph, ADC_FLAG_EORC | ADC_FLAG_STRC);
#endif
    return RT_EOK;
}

static struct rt_adc_ops gd32_adc_ops = {
    .enabled = gd32_adc_enabled,
    .convert = gd32_adc_convert,
};

static int rt_hw_adc_init(void)
{
    int ret, i = 0;

    for (; i < sizeof(adc_obj) / sizeof(adc_obj[0]); i++)
    {
        ret = rt_hw_adc_register(adc_obj[i].adc, \
            (const char *)adc_obj[i].device_name, \
            &gd32_adc_ops, &adc_obj[i]);
        if (ret != RT_EOK)
        {
            /* TODO err handler */
            LOG_E("failed register %s, err=%d", adc_obj[i].device_name, ret);
        }
    }

    return ret;
}
INIT_BOARD_EXPORT(rt_hw_adc_init);
#endif

